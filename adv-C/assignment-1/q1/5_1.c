#include <stdio.h>

int main(void) {
  FILE *f = fopen("q5.txt", "a");
  if (!f) return 1;
  fputs("line 1\nline 2\nline 3\n", f);
  fclose(f);
  return 0;
}
