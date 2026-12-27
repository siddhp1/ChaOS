#include "libc/libc.h"

int main(void) {
  write(1, "Hello, World!\n", 14);

  // TODO: Make test more rigorous
  write(1, "FP attempt\n", 11);
  volatile float x = 1.0f, y = 2.0f;
  float result = x + y;
  if (result != 3.0f) {
    write(1, "FP attempt failed\n", 18);
    return 1;
  }
  write(1, "FP attempt succeeded\n", 21);

  return 0;
}
