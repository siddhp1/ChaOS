FROM ubuntu:26.04 AS base

ENV DEBIAN_FRONTEND=noninteractive

# Both builders use /build/src for sources and /build/out for CMake output.
FROM base AS builder

RUN apt-get update \
  && apt-get install -y --no-install-recommends \
    bison \
    build-essential \
    ca-certificates \
    clang \
    cmake \
    curl \
    flex \
    llvm \
    ninja-build \
    patch \
    python3 \
    python3-yaml \
    xz-utils \
  && rm -rf /var/lib/apt/lists/*

WORKDIR /build

ARG BUILD_JOBS=4

# Build Doxygen for the development container using the native compiler.
FROM builder AS doxygen-builder

ARG DOXYGEN_VERSION=1.17.0
ARG DOXYGEN_RELEASE=Release_1_17_0
ARG DOXYGEN_SOURCE_SHA256=fa4c3dd78785abc11ccc992bc9c01e7a8c3120fe14b8a8dfd7cefa7014530814

RUN curl --fail --location --retry 3 --output doxygen.tar.gz \
    "https://github.com/doxygen/doxygen/releases/download/${DOXYGEN_RELEASE}/doxygen-${DOXYGEN_VERSION}.src.tar.gz" \
  && echo "${DOXYGEN_SOURCE_SHA256}  doxygen.tar.gz" | sha256sum --check - \
  && mkdir src \
  && tar --extract --file doxygen.tar.gz --directory src --strip-components=1 \
  && rm doxygen.tar.gz

RUN cmake -S src -B out -G Ninja \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_INSTALL_PREFIX=/usr/local \
    -Dbuild_wizard=NO \
  && cmake --build out --parallel "${BUILD_JOBS}" \
  && cmake --install out \
  && doxygen --version | grep --quiet "^${DOXYGEN_VERSION}"

# Use one verified LLVM release for both libc and libc++.
FROM builder AS llvm-sources

ARG LLVM_VERSION=21.1.8
ARG LLVM_SOURCE_SHA256=4633a23617fa31a3ea51242586ea7fb1da7140e426bd62fc164261fe036aa142

RUN curl --fail --location --retry 3 --output llvm.tar.xz \
    "https://github.com/llvm/llvm-project/releases/download/llvmorg-${LLVM_VERSION}/llvm-project-${LLVM_VERSION}.src.tar.xz" \
  && echo "${LLVM_SOURCE_SHA256}  llvm.tar.xz" | sha256sum --check - \
  && mkdir src \
  && tar --extract --file llvm.tar.xz --directory src --strip-components=1 \
    "llvm-project-${LLVM_VERSION}.src/cmake" \
    "llvm-project-${LLVM_VERSION}.src/libc" \
    "llvm-project-${LLVM_VERSION}.src/libcxx" \
    "llvm-project-${LLVM_VERSION}.src/libcxxabi" \
    "llvm-project-${LLVM_VERSION}.src/llvm/cmake" \
    "llvm-project-${LLVM_VERSION}.src/llvm/include" \
    "llvm-project-${LLVM_VERSION}.src/runtimes" \
    "llvm-project-${LLVM_VERSION}.src/third-party" \
  && rm llvm.tar.xz

# Generate target headers only. No C++ runtime or ABI library is linked.
FROM llvm-sources AS libcxx-headers

RUN cmake -S src/runtimes -B out -G "Unix Makefiles" \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_C_COMPILER=clang \
    -DCMAKE_CXX_COMPILER=clang++ \
    -DCMAKE_SYSTEM_NAME=Generic \
    -DCMAKE_SYSTEM_PROCESSOR=aarch64 \
    -DCMAKE_C_COMPILER_TARGET=aarch64-none-elf \
    -DCMAKE_CXX_COMPILER_TARGET=aarch64-none-elf \
    -DCMAKE_TRY_COMPILE_TARGET_TYPE=STATIC_LIBRARY \
    -DLLVM_ENABLE_RUNTIMES=libcxx \
    -DLLVM_INCLUDE_TESTS=OFF \
    -DLIBCXX_CXX_ABI=none \
    -DLIBCXX_ENABLE_SHARED=OFF \
    -DLIBCXX_ENABLE_THREADS=OFF \
    -DLIBCXX_ENABLE_EXCEPTIONS=OFF \
    -DLIBCXX_ENABLE_RTTI=OFF \
    -DLIBCXX_ENABLE_LOCALIZATION=OFF \
    -DLIBCXX_ENABLE_FILESYSTEM=OFF \
    -DLIBCXX_ENABLE_RANDOM_DEVICE=OFF \
    -DLIBCXX_ENABLE_WIDE_CHARACTERS=OFF \
    -DLIBCXX_ENABLE_MONOTONIC_CLOCK=OFF \
    -DLIBCXX_ENABLE_TIME_ZONE_DATABASE=OFF \
    -DLIBCXX_ENABLE_UNICODE=OFF \
    -DLIBCXX_HAS_TERMINAL_AVAILABLE=OFF \
    -DCMAKE_INSTALL_PREFIX=/opt/libcxx \
  && cmake --build out --parallel "${BUILD_JOBS}" --target install-cxx-headers

FROM llvm-sources AS llvm-libc-builder

RUN cmake -S src/runtimes -B out -G Ninja \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_C_COMPILER=clang \
    -DCMAKE_CXX_COMPILER=clang++ \
    -DLLVM_INCLUDE_TESTS=OFF \
    -DLLVM_ENABLE_RUNTIMES=libc \
    -DLLVM_LIBC_FULL_BUILD=ON \
    -DLIBC_TARGET_TRIPLE=aarch64-none-elf

# Userspace uses the default bare-metal configuration.
FROM llvm-libc-builder AS userspace-libc

RUN cmake --build out --parallel "${BUILD_JOBS}" --target libc install-libc-headers

# Use scalar memory operations in the kernel to preserve userspace FP and SIMD registers.
FROM llvm-libc-builder AS kernel-libc

COPY third_party/llvm-libc/entrypoints.txt third_party/llvm-libc/headers.txt kernel-config/
COPY third_party/llvm-libc/patches/aarch64-no-neon.patch kernel-config/

RUN patch --directory=src --strip=1 --fuzz=0 < kernel-config/aarch64-no-neon.patch \
  && cp src/libc/config/baremetal/config.json kernel-config/

# Reuse the common CMake cache and override only the kernel settings.
RUN cmake -S src/runtimes -B out \
    -DLIBC_CONFIG_PATH=/build/kernel-config \
    -DLIBC_CONF_SCANF_DISABLE_FLOAT=ON \
    -DLIBC_COMPILE_OPTIONS_DEFAULT=-mgeneral-regs-only \
  && cmake --build out --parallel "${BUILD_JOBS}" --target libc install-libc-headers

# Keep build-only dependencies and source trees out of the development image.
FROM base AS chaos

RUN apt-get update \
  && apt-get install -y --no-install-recommends \
    ca-certificates \
    clang \
    clang-format \
    clang-tidy \
    cpio \
    curl \
    git \
    graphviz \
    lld \
    llvm \
    make \
    python3 \
    python3-pip \
  && rm -rf /var/lib/apt/lists/*

COPY --from=doxygen-builder /usr/local/bin/doxygen /usr/local/bin/doxygen
COPY --from=libcxx-headers /opt/libcxx/include/c++/v1/ /opt/llvm-libc/aarch64/include/c++/v1/
COPY --from=userspace-libc /build/out/libc/lib/libc.a /opt/llvm-libc/aarch64/userspace/lib/
COPY --from=userspace-libc /usr/local/include/ /opt/llvm-libc/aarch64/userspace/include/
COPY --from=kernel-libc /build/out/libc/lib/libc.a /opt/llvm-libc/aarch64/kernel/lib/
COPY --from=kernel-libc /usr/local/include/ /opt/llvm-libc/aarch64/kernel/include/

WORKDIR /workspace

CMD ["/bin/bash"]
