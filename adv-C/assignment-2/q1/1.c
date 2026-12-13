#include <stdio.h>

enum colors {
  RED,         // 0
  GREEN = 5,   // 5
  BLUE,        // 6
  YELLOW = 10, // 10
  BLACK        // 11
};

int main() {
  //__________________________0_____5_____6______10______11_
  printf("%d %d %d %d %d\n", RED, GREEN, BLUE, YELLOW, BLACK);
}
