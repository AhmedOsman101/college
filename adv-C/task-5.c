#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LEN 256

static FILE *open_or_exit(const char *path, const char *mode) {
  FILE *file = fopen(path, mode);
  if (!file) {
    fprintf(stderr, "Error: %s\n", strerror(errno));
    exit(EXIT_FAILURE);
  }
  return file;
}

static void names_file(void) {
  int n;
  char name[LEN];
  if (scanf("%d", &n) != 1) return;

  FILE *file = open_or_exit("names.txt", "w");
  while (n-- > 0 && scanf("%255s", name) == 1) fprintf(file, "%s\n", name);
  fclose(file);

  file = open_or_exit("names.txt", "a");
  if (scanf("%255s", name) == 1) fprintf(file, "%s\n", name);
  fclose(file);

  file = open_or_exit("names.txt", "r");
  int c;
  while ((c = fgetc(file)) != EOF) putchar(c);
  fclose(file);
}

static void grades_report(void) {
  int n, grade, best = 0, sum = 0, count = 0;
  char name[LEN], best_name[LEN];
  if (scanf("%d", &n) != 1) return;

  FILE *file = open_or_exit("grades.txt", "w");
  while (n-- > 0 && scanf("%255s %d", name, &grade) == 2) {
    fprintf(file, "%s %d\n", name, grade);
  }
  fclose(file);

  file = open_or_exit("grades.txt", "r");
  while (fscanf(file, "%255s %d", name, &grade) == 2) {
    sum += grade;
    if (count++ == 0 || grade > best) {
      best = grade;
      strcpy(best_name, name);
    }
  }
  fclose(file);

  if (count == 0) return;
  printf("Average: %.2f\n", (double)sum / count);
  printf("Highest: %s %d\n", best_name, best);
}

static void safe_file_reader(void) {
  char path[LEN];
  if (scanf("%255s", path) != 1) return;

  FILE *file = open_or_exit(path, "r");
  int c, last = '\n', lines = 0, words = 0;
  while ((c = fgetc(file)) != EOF) {
    if (c == '\n') lines++;
    if (!isspace(c) && isspace(last)) words++;
    last = c;
  }
  if (last != '\n') lines++;
  fclose(file);

  printf("Lines: %d\nWords: %d\n", lines, words);
}

int main(void) {
  puts("--- 1. Names file ---");
  names_file();

  puts("--- 2. Grades report ---");
  grades_report();

  puts("--- 3. Safe file reader ---");
  safe_file_reader();

  return EXIT_SUCCESS;
}