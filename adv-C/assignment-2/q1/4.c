#include <errno.h>
#include <stdio.h>
#include <string.h>

void count(FILE* file, int *words, int *chars) {
  // start from -1 to skip the \0 NUL terminator from the count
  *words = 0, *chars = -1;
  char current;

  do {
    current = getc(file);
    if (current == ' ' || current == '\n') *words += 1;
    else *chars += 1;
  } while (current != EOF);
}

int main() {
  FILE *file = fopen("pattern.txt", "w");
  if (!file) {
    fprintf(stderr, "fopen: %s\n", strerror(errno));
    return 1;
  }

  int words, chars;
  count(file, &words, &chars);

  printf("The number of words in the file test.txt are: %d\n", words);
  printf("The number of characters in the file test.txt are: %d\n", chars);

  if (fclose(file) != 0) {
    perror("fclose");
    return 1;
  }

  return 0;
}
