# Device files {#device_files}

Device files let programs access devices through `open()`, `read()`, `write()`,
and `close()`. The static rootfs `/dev` directory looks up names in a device
registry.

## Devices

| Path | Read | Write |
| --- | --- | --- |
| `/dev/console` | Read echoed UART input with basic line editing. | Send bytes to the UART. |
| `/dev/null` | Return EOF immediately. | Discard bytes and return the count. |
| `/dev/zero` | Fill the buffer with zeros and return the count. | Discard bytes and return the count. |

Console input converts CR and LF to `\n` and handles backspace and delete.
Output converts newlines to CRLF. Console I/O may block; null and zero do not
wait for hardware. Device I/O does not advance the file position.

## Registration and startup

A `char_device` contains a name, read/write functions, and optional device data.
`device_register()` stores its address in a table with space for eight devices.
It does not copy the description. The description, name, functions, and data
must remain available while the kernel runs.

Names must be unique, nonempty path components of at most `VFS_NAME_MAX` bytes.
Names containing `/`, and the names `.` and `..`, are rejected.
The open syscall accepts paths up to 511 bytes, enough for `/dev/` followed by
a 255-byte device name.

Boot runs these steps:

1. `vfs_init()` initializes rootfs, including `/dev`.
2. `devices_init()` registers console, null, and zero.
3. `process_stdio_init()` opens `/dev/console` for descriptors 0, 1, and 2.

Registration happens once during boot. Device removal and concurrent
registration are unsupported. Registration failures stop boot; earlier
registrations are not rolled back.

## Lookup and opening

The `/dev` inode uses `device_dir_ops` to resolve registered names.
For `open("/dev/zero", 0, 0)`:

1. Rootfs lookup finds `/dev`.
2. Device lookup finds `zero` and creates a dentry and an `INODE_CHR` inode.
3. `vfs_open()` creates a file using the inode's operations and state.
4. `sys_open()` installs the file in the process's descriptor table.

Directories cannot be opened. Failed opens release temporary objects.
Paths ending in `/` must name a directory; `/dev/null/` returns `-ENOTDIR`.
The device directory needs neither writable ramfs nor a separate mount.

## Syscall behavior

Reads and writes transfer data through a 128-byte kernel buffer. A single
`read()` returns at most 128 bytes. `write()` handles larger buffers in chunks
and stops when finished, when the device accepts no more data, or on an error.

Use `open(path, 0, 0)`. The flags argument must be zero, and the mode argument
is ignored. Read-only and write-only access restrictions are not implemented.

## Errors

General filesystem errors are described in the
[filesystem documentation](https://github.com/siddhp1/ChaOS/blob/fs-docs/docs/filesystem.md#errors).

Device registration returns `-EINVAL` if the name is already registered and
`-ENOMEM` if the registry is full.

Console reads and writes return `-1` for a null buffer. Console writes also
return `-EINVAL` if the requested length exceeds `LONG_MAX`.

[System calls](@ref system_calls) |
[Interrupts and drivers](@ref interrupts_drivers)

[ChaOS documentation](@ref mainpage)
