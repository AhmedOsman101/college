#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
**********
 ********
  ******
   ****
    **
     *
*/

void str_repeat(FILE* file, const char *s, int n) {
  for (int i = 0; i < n; i++) {
    fputs(s, file);
  }
}

void printRow(FILE* file, int width, int depth, int *totalStars) {
  int stars = width - (depth * 2);
  int spaces = (width - stars) / 2;

  if (stars == 0) stars = 1; // stars = 0 means last row

  str_repeat(file, " ", spaces);
  str_repeat(file, "*", stars);
  fputs("\n", file);

  *totalStars += stars;

  if (stars == 1) return;
  printRow(file, width, depth + 1, totalStars);
}

int main(int argc, char **argv) {
  int rows = argc == 2 ? atoi(argv[1]) : 6;
  if (rows <= 0) rows = 6;

  int width = (rows - 1) * 2, totalStars = 0;

  FILE *file = fopen("pattern.txt", "w");
  if (!file) {
    fprintf(stderr, "fopen: %s\n", strerror(errno));
    return 1;
  }

  printRow(file, width, 0, &totalStars);
  fprintf(file, "totalStars = %d\n", totalStars);
  printf("[Task 1.3] Wrote to pattern.txt\n");

  if (fclose(file) != 0) {
    perror("fclose");
    return 1;
  }

  return 0;
}
