CC := clang --target=aarch64-none-elf
LD := ld.lld
AS := $(CC)
AR := llvm-ar
NM := llvm-nm
OBJCOPY := llvm-objcopy
OBJDUMP := llvm-objdump
READELF := llvm-readelf

DEBUG ?= true
LLVM_LIBC_ROOT ?= /opt/llvm-libc/aarch64

COMMON_CFLAGS := -std=c23 -ffreestanding -nostdlibinc -Wall -Wextra -MMD -MP

ifeq ($(DEBUG),true)
COMMON_CFLAGS += -g -O0 -fno-omit-frame-pointer
endif
