#include <errno.h>
#include <stdio.h>
#include <string.h>

void count(FILE* file) {
  int words = 0, chars = -1;
  char current;

  do {
    current = getc(file);
    if (current == ' ' || current == '\n') words += 1;
    else chars += 1;
  } while (current != EOF);

  printf("The number of words in the file test.txt are: %d\n", words);
  printf("The number of characters in the file test.txt are: %d\n", chars);
}

int main() {
  FILE *file = fopen("test.txt", "r");
  if (!file) {
    fprintf(stderr, "fopen: %s\n", strerror(errno));
    return 1;
  }

  count(file);

  fclose(file);

  return 0;
}
