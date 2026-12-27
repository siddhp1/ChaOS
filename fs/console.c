#include "fs/console.h"

#include <limits.h>
#include <stddef.h>

#include "drivers/uart.h"
#include "fs/file.h"
#include "fs/vfs.h"
#include "kernel/errno.h"

long console_read(struct file* file, void* buf, size_t len) {
  (void)file;

  char* kbuf = (char*)buf;
  size_t count = 0;

  if (!buf) return -1;
  if (len == 0) return 0;

  while (count < len) {
    char c;

    if (uart_read(&c, 1) != 1) break;

    if (c == '\r' || c == '\n') {
      kbuf[count++] = '\n';
      uart_write("\n", 1);
      break;
    }

    if (c == '\b' || c == 127) {
      if (count > 0) {
        count--;
        uart_write("\b \b", 3);
      }
      continue;
    }

    kbuf[count++] = c;

    uart_write(&c, 1);
  }

  return (long)count;
}

long console_write(struct file* file, const void* buf, size_t len) {
  (void)file;

  if (!buf) return -1;
  if (len == 0) return 0;

  if (len > LONG_MAX) return -EINVAL;

  return uart_write((const char*)buf, (long)len);
}

int process_stdio_init(struct task* task) {
  if (!task) {
    return -1;
  }

  for (int fd = 0; fd < 3; ++fd) {
    struct file* file = NULL;

    if (vfs_open("/dev/console", 0, &file) < 0) {
      goto fail;
    }

    if (fd_install_at(task, file, fd) < 0) {
      file_unref(file);
      goto fail;
    }
  }
  return 0;

fail:
  fd_table_close_all(task);
  return -1;
}
