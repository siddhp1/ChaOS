#ifndef DEVICE_H
#define DEVICE_H

#include "fs/file.h"
#include "fs/vfs.h"

/**
 * @file
 * @brief Boot-time character-device registration and VFS directory lookup.
 */

/**
 * @brief A character device's name, functions, and data.
 *
 * Registration stores a pointer to this description without copying it.
 * The description and everything it points to must remain available while
 * the kernel runs. Open files use the same functions and data.
 *
 * @see @ref device_files
 */
struct char_device {
  /** Unique, nonempty pathname component beneath `/dev`. */
  const char* name;
  /** Operations table shared by every opening of this device. */
  const struct file_ops* ops;
  void* data;
};

/**
 * @brief Registers a permanent device description without allocating memory.
 * @param[in] device Description that remains available while the kernel runs.
 * @return 0 on success; -EINVAL for invalid arguments, an invalid name, or a
 * duplicate name; -ENAMETOOLONG if the name exceeds VFS_NAME_MAX; or -ENOMEM
 * if the eight-entry registration table is full.
 * @see devices_init()
 */
int device_register(const struct char_device* device);

/**
 * @brief Registers the built-in console, null, and zero devices.
 * @return 0 on success, or the first negative device_register() error.
 */
int devices_init(void);

/**
 * @brief Lookup operations assigned to the rootfs `/dev` directory.
 * Successful lookup returns an owned dentry with a character-device inode.
 */
extern const struct inode_ops device_dir_ops;

#endif
