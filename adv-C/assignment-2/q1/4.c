#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

void count(FILE* file, int *words, int *chars) {
  *words = 0, *chars = 0;
  int current;
  bool inWord = false;

  while ((current = getc(file)) != EOF) {
    if (current == ' ' || current == '\n' || current == '\t') {
      inWord = false; // a separator ends the current word
    } else {
      *chars += 1;
      // first character after a separator
      if (!inWord) {
        *words += 1;
        inWord = true;
      }
    }
  }
}

int main() {
  FILE *file = fopen("test.txt", "r");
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
