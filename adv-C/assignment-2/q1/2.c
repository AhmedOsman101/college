#include <stdio.h>

#define foo(x, y) x / y + x

int main() {
  int i = -6, j = 3;
  /*
    x = -6 + 3 = -3
    y = 3
    x / y + x = -6 + 3 / 3 + -6 + 3
    = -6 + 1 + -6 + 3
    = -8
  */
  printf("%d\n", foo(i + j, 3));
  return 0;
}
