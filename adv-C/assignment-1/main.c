#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *str_repeat(const char *s, int n) {
  int len = strlen(s);

  // allocate the string buffer
  char *buf = malloc(len * n + 1);
  if (!buf) return NULL;

  // fill the buffer
  for (int i = 0; i < n; i++) memcpy(buf + i * len, s, len);

  // add the NUL terminator and return the string
  buf[len * n] = '\0';
  return buf;
}

void logger(const char *str) {
  printf("=== %s ===\n", str);
}

int main() {
  logger("Assignment 1");

  return 0;
}
