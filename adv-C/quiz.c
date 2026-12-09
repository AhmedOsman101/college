#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define __STR__(x) #x
#define STR(x) __STR__(x)
#define WORD_MAX 99

typedef enum {
  INT_T,
  FLOAT_T,
  WORD_T
} Type;

typedef struct {
  Type type;
  union {
    int i;
    double d;
    char *s;
  } value;
} Token;

Type detectType(const char *str) {
  int dots = 0;
  int len = strlen(str);
  if (len == 0) return WORD_T;

  for (int i = 0; i < len; i++) {
    if (isdigit((unsigned char)str[i])) continue;
    if (str[i] == '.' && dots == 0 && i > 0 && i < len - 1) {
      dots++;
      continue;
    }
    return WORD_T;
  }
  return dots ? FLOAT_T : INT_T;
}

/* Requirement 5: Recursive, no loops, no allocation */
void reversePrint(const char *s) {
  if (*s == '\0') return;
  reversePrint(s + 1);
  putchar(*s);
}

void analyze(Token *arr, int n, int *sumInt, double *sumFloat) {
  char longest[WORD_MAX + 1] = {0};
  int longestLen = 0;
  for (int i = 0; i < n; i++) {
    switch (arr[i].type) {
      case INT_T:
        (*sumInt) += arr[i].value.i;
        break;

      case FLOAT_T:
        (*sumFloat) += arr[i].value.d;
        break;

      case WORD_T: {
          int len = strlen(arr[i].value.s);
          if (len > longestLen) {
            longestLen = len;
            strcpy(longest, arr[i].value.s);
          }
          break;
        }
    }
  }

  printf("Sum of ints: %d\n", *sumInt);
  printf("Sum of floats: %.2f\n", *sumFloat);
  if (longestLen == 0) printf("No words\n");
  else {
    printf("Longest word: %s\n", longest);
    printf("Reversed: ");
    reversePrint(longest);
    printf("\n");
  }
}

int main() {
  int len, sumInt = 0;
  double sumFloat = 0;

  if (scanf("%d", &len) != 1 || len <= 0) {
    fprintf(stderr, "bad count\n");
    return 1;
  }

  Token *tokens = calloc(len, sizeof(Token));
  if (!tokens) {
    perror("alloc");
    return 1;
  }

  for (int i = 0; i < len; i++) {
    char buf[WORD_MAX + 1];

    if (scanf("%" STR(WORD_MAX) "s", buf) != 1) {
      // cleanup if input fails
      for (int j = 0; j < i; j++) {
        if (tokens[j].type == WORD_T) free(tokens[j].value.s);
      }
      free(tokens);
      return 1;
    }

    Type type = detectType(buf);
    switch (type) {
      case INT_T:
        tokens[i].type = INT_T;
        tokens[i].value.i = atoi(buf);
        break;

      case FLOAT_T:
        tokens[i].type = FLOAT_T;
        tokens[i].value.d = atof(buf);
        break;

      case WORD_T:
        tokens[i].type = WORD_T;
        tokens[i].value.s = malloc(strlen(buf) + 1);
        if (!tokens[i].value.s) {
          perror("alloc");
          /* Cleanup previously allocated words if malloc fails */
          for (int j = 0; j < i; j++) {
            if (tokens[j].type == WORD_T) free(tokens[j].value.s);
          }
          free(tokens);
          return 1;
        }
        strcpy(tokens[i].value.s, buf);
        break;
    }
  }

  analyze(tokens, len, &sumInt, &sumFloat);

  // cleanup
  for (int i = 0; i < len; i++) {
    if (tokens[i].type == WORD_T) free(tokens[i].value.s);
  }
  free(tokens);

  return 0;
}

