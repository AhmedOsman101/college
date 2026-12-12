#include <errno.h>
#include <stdio.h>
#include <string.h>

int main() {
  FILE *file = fopen("q5.txt", "a");

  if (!file) {
    fprintf(stderr, "fopen: %s\n", strerror(errno));
    return 1;
  }

  fputs("line 1\nline 2\nline 3\n", file);
  printf("[Task 1.5] Wrote to q5.txt\n");

  if (fclose(file) != 0) {
    perror("fclose");
    return 1;
  }

  return 0;
}
