#include <stddef.h>

#include "fs/file.h"
#include "fs/vfs.h"
#include "kernel/errno.h"
#include "kernel/scheduler/scheduler.h"
#include "kernel/user_access.h"
#include "syscall_handlers.h"

long sys_open(long user_path_addr, long flags, long mode, long a3, long a4,
              long a5) {
  (void)a3;
  (void)a4;
  (void)a5;
  (void)mode;

  if (!current_task || user_path_addr == 0 || flags != 0) return -EINVAL;

  char path[VFS_PATH_MAX];
  if (copy_user_cstr(path, (const char*)user_path_addr, sizeof(path)) < 0) {
    return -1;
  }

  struct file* file = NULL;

  long err = vfs_open(path, 0, &file);
  if (err < 0) return err;

  int fd = fd_install(current_task, file);
  if (fd < 0) {
    file_unref(file);
    return fd;
  }

  return fd;
}
