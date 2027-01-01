# Toolchain & configuration
include ../config.mk

# Flags
CFLAGS = $(COMMON_CFLAGS)
CFLAGS += -idirafter $(LLVM_LIBC_ROOT)/userspace/include

CFLAGS += -I.

LDFLAGS = -T user_linker.ld
LLVM_LIBC ?= $(LLVM_LIBC_ROOT)/userspace/lib/libc.a

# Sources & derived
LIBC_SRC = \
	libc/execve.c \
	libc/exit.c \
	libc/fork.c \
	libc/read.c \
	libc/syscall.c \
	libc/wait.c \
	libc/waitpid.c \
	libc/write.c

SRC = \
	hello.c \
	init.c \
	sh.c \
	user_boot.S \
	$(LIBC_SRC)

OBJ = $(SRC:.c=.o)
OBJ := $(OBJ:.S=.o)
DEPS = $(OBJ:.o=.d)
-include $(DEPS)

LIBC_OBJ  = $(patsubst %.c,%.o,$(LIBC_SRC))
ENTRY_OBJ = user_boot.o

PROGRAMS = init hello sh
BINS     = $(patsubst %,%.bin,$(PROGRAMS))
ELFS     = $(patsubst %,%.elf,$(PROGRAMS))

# Top-level targets
.DEFAULT_GOAL := all
.SECONDARY: $(ELFS) $(OBJ)

all: $(BINS)

# Build rules
$(OBJ): ../config.mk

%.bin: %.elf
	$(OBJCOPY) -O binary $< $@

%.elf: %.o $(ENTRY_OBJ) $(LIBC_OBJ) $(LLVM_LIBC)
	$(LD) $(LDFLAGS) -o $@ $(ENTRY_OBJ) $< $(LIBC_OBJ) $(LLVM_LIBC)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

%.o: %.S
	$(CC) $(CFLAGS) -c $< -o $@

# Clean
clean:
	rm -f $(OBJ) $(DEPS) $(BINS) $(ELFS)
