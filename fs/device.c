#include "fs/device.h"

#include <stddef.h>

#include "fs/console.h"
#include "fs/file.h"
#include "fs/vfs.h"
#include "kernel/errno.h"
#include "kernel/string.h"

/**
 * @file
 * @brief Device registration, `/dev` lookup, and console/null/zero operations.
 */

#define MAX_DEVICES 8

static const struct char_device* devices[MAX_DEVICES];
static size_t device_count;

static const struct char_device* device_find(const char* name) {
  for (size_t i = 0; i < device_count; ++i) {
    if (strcmp(devices[i]->name, name) == 0) {
      return devices[i];
    }
  }
  return NULL;
}

int device_register(const struct char_device* device) {
  if (!device || !device->name || !device->ops) {
    return -EINVAL;
  }

  size_t len = 0;
  while (device->name[len] != '\0') {
    if (len == VFS_NAME_MAX) {
      return -ENAMETOOLONG;
    }
    if (device->name[len] == '/') {
      return -EINVAL;
    }
    ++len;
  }
  if (len == 0 || strcmp(device->name, ".") == 0 ||
      strcmp(device->name, "..") == 0) {
    return -EINVAL;
  }
  if (device_find(device->name)) {
    return -EINVAL;
  }
  if (device_count == MAX_DEVICES) {
    return -ENOMEM;
  }

  devices[device_count++] = device;
  return 0;
}

static int device_lookup(struct inode* dir, const char* name,
                         struct dentry** out) {
  if (!out) {
    return -EINVAL;
  }
  *out = NULL;
  if (!dir || !name) {
    return -EINVAL;
  }
  if (dir->type != INODE_DIR) {
    return -ENOTDIR;
  }

  const struct char_device* device = device_find(name);
  if (!device) {
    return -ENOENT;
  }

  struct inode* inode = inode_alloc();
  if (!inode) {
    return -ENOMEM;
  }
  inode->type = INODE_CHR;
  inode->f_ops = device->ops;
  inode->data = device->data;

  struct dentry* dentry = dentry_alloc();
  if (!dentry) {
    inode_unref(inode);
    return -ENOMEM;
  }
  strncpy(dentry->name, name, VFS_NAME_MAX);
  dentry->name[VFS_NAME_MAX] = '\0';
  dentry->inode = inode;
  *out = dentry;
  return 0;
}

const struct inode_ops device_dir_ops = {.lookup = device_lookup};

static long null_read(struct file* file, void* buf, size_t len) {
  (void)file;
  (void)buf;
  (void)len;
  return 0;
}

static long discard_write(struct file* file, const void* buf, size_t len) {
  (void)file;
  (void)buf;
  return (long)len;
}

static long zero_read(struct file* file, void* buf, size_t len) {
  (void)file;
  if (len == 0) {
    return 0;
  }
  if (!buf) {
    return -EINVAL;
  }
  memset(buf, 0, len);
  return (long)len;
}

static const struct file_ops console_ops = {
    .read = console_read,
    .write = console_write,
};
static const struct file_ops null_ops = {
    .read = null_read,
    .write = discard_write,
};
static const struct file_ops zero_ops = {
    .read = zero_read,
    .write = discard_write,
};

static const struct char_device builtin_devices[] = {
    {.name = "console", .ops = &console_ops},
    {.name = "null", .ops = &null_ops},
    {.name = "zero", .ops = &zero_ops},
};

int devices_init(void) {
  for (size_t i = 0; i < sizeof(builtin_devices) / sizeof(builtin_devices[0]);
       ++i) {
    int err = device_register(&builtin_devices[i]);
    if (err < 0) {
      return err;
    }
  }
  return 0;
}
