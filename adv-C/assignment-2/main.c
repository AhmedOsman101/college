#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

char *str_repeat(const char *s, int n) {
  size_t len = strlen(s);

  // reject a negative count and an overflow in len * n + 1
  if (n < 0) return NULL;
  if (len > 0 && (size_t)n > (SIZE_MAX - 1) / len) return NULL;

  // allocate the string buffer
  size_t total = len * (size_t)n + 1;
  char *buf = malloc(total);
  if (!buf) return NULL;

  // fill the buffer
  for (int i = 0; i < n; i++) memcpy(buf + (size_t)i * len, s, len);

  // add the NUL terminator and return the string
  buf[len * (size_t)n] = '\0';
  return buf;
}

void logger(const char *str) {
  printf("=== %s ===\n", str);
}

int main() {
  logger("Assignment 2");

  return 0;
}
