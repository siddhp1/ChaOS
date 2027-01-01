CC := clang --target=aarch64-linux-gnu
LD := ld.lld
AS := $(CC)
AR := llvm-ar
NM := llvm-nm
OBJCOPY := llvm-objcopy
OBJDUMP := llvm-objdump
READELF := llvm-readelf

DEBUG ?= true

COMMON_CFLAGS := -std=c23 -ffreestanding -Wall -Wextra -MMD -MP

ifeq ($(DEBUG),true)
COMMON_CFLAGS += -g -O0 -fno-omit-frame-pointer
endif
