#include <string.h>

#include "libc/libc.h"

int main(void) {
  write(1,
        " ░▒▓██████▓▒░░▒▓█▓▒░░▒▓█▓▒░░▒▓██████▓▒░ ░▒▓██████▓▒░ ░▒▓███████▓▒░\n",
        194);
  write(1, "░▒▓█▓▒░░▒▓█▓▒░▒▓█▓▒░░▒▓█▓▒░▒▓█▓▒░░▒▓█▓▒░▒▓█▓▒░░▒▓█▓▒░▒▓█▓▒░\n",
        179);
  write(1, "░▒▓█▓▒░      ░▒▓█▓▒░░▒▓█▓▒░▒▓█▓▒░░▒▓█▓▒░▒▓█▓▒░░▒▓█▓▒░▒▓█▓▒░\n",
        167);
  write(1,
        "░▒▓█▓▒░      ░▒▓████████▓▒░▒▓████████▓▒░▒▓█▓▒░░▒▓█▓▒░░▒▓██████▓▒░\n",
        185);
  write(1,
        "░▒▓█▓▒░      ░▒▓█▓▒░░▒▓█▓▒░▒▓█▓▒░░▒▓█▓▒░▒▓█▓▒░░▒▓█▓▒░      ░▒▓█▓▒░\n",
        176);
  write(1,
        "░▒▓█▓▒░░▒▓█▓▒░▒▓█▓▒░░▒▓█▓▒░▒▓█▓▒░░▒▓█▓▒░▒▓█▓▒░░▒▓█▓▒░      ░▒▓█▓▒░\n",
        188);
  write(1,
        " ░▒▓██████▓▒░░▒▓█▓▒░░▒▓█▓▒░▒▓█▓▒░░▒▓█▓▒░░▒▓██████▓▒░░▒▓███████▓▒░\n",
        195);

  char buf[64];

  while (1) {
    write(1, "$ ", 2);

    long n = read(0, buf, 63);
    if (n <= 0) continue;
    buf[n] = '\0';

    while (n > 0 && (buf[n - 1] == ' ' || buf[n - 1] == '\n')) {
      buf[--n] = '\0';
    }
    if (n == 0) continue;

    if (strcmp(buf, "hello") == 0) {
      int pid = fork();
      if (pid == 0) {
        execve("bin/hello", 0);
        write(1, "exec failed\n", 12);  // execve should not return
        exit(1);
      }
      // Parent continues
      int status;
      waitpid(pid, &status);
    } else if (strcmp(buf, "exit") == 0) {
      write(1, "Goodbye\n", 8);
      exit(0);
    } else {
      write(1, "unknown: ", 9);
      long len = 0;
      while (buf[len]) len++;
      write(1, buf, len);
      write(1, "\n", 1);
    }
  }
}
