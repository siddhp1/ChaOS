TARGET := aarch64-none-elf
CC := clang --target=$(TARGET)
CXX := clang++ --target=$(TARGET)
LD := ld.lld
AS := $(CC)
AR := llvm-ar
NM := llvm-nm
OBJCOPY := llvm-objcopy
OBJDUMP := llvm-objdump
READELF := llvm-readelf

DEBUG ?= true
LLVM_LIBC_ROOT ?= /opt/llvm-libc/aarch64

COMMON_FLAGS := -ffreestanding -nostdlibinc -Wall -Wextra -MMD -MP

ifeq ($(DEBUG),true)
COMMON_FLAGS += -g -O0 -fno-omit-frame-pointer
endif

CFLAGS = $(COMMON_FLAGS) -std=c23
CXXFLAGS = $(COMMON_FLAGS) -std=c++23 -nostdinc++ -fno-exceptions -fno-rtti
CXXFLAGS += -isystem $(LLVM_LIBC_ROOT)/include/c++/v1

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

%.o: %.S
	$(CC) $(COMMON_FLAGS) -c $< -o $@
