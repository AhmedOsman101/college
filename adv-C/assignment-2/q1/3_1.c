#include <errno.h>
#include <stdio.h>
#include <string.h>

void str_repeat(FILE* file, char *s, int n) {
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
  fprintf(file, "\n");

  *totalStars += stars;

  if (stars == 1) return;
  printRow(file, width, depth + 1, totalStars);
}

int main() {
  int rows = 6, width = (rows - 1) * 2, totalStars = 0;

  FILE *file = fopen("pattern.txt", "w");
  if (!file) {
    fprintf(stderr, "fopen: %s\n", strerror(errno));
    return 1;
  }

  printRow(file, width, 0, &totalStars);
  fprintf(file, "totalStars = %d\n", totalStars);

  fclose(file);
  return 0;
}

