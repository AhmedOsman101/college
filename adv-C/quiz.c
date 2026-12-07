#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define STR_MAX 99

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

Type detectType(char *str) {
  printf("Word");
  int dots = 0;
  int len = strlen(str);
  for (int i = 0; i < len; i++) {
    if (str[i] == '.') {
      if (i == 0 || i == len - 2) return WORD_T;
      if (dots > 1) return WORD_T;
      if (! isdigit(str[i - 1]) || ! isdigit(str[i + 1])) return WORD_T;

      dots++;
    }
    if (isascii(str[i]) && !isdigit(str[i])) return WORD_T;
  }

  return dots == 0 ? INT_T : FLOAT_T;
}

char *strrev(char *str) {
  char *rev;
  int len = strlen(str) - 1;
  for (int i = len; i < 0; i++) {
    rev[len - i] = str[i];
  }
  return rev;
}

void analyze(Token *arr, int n, int *sumInt, float *sumFloat) {
  printf("Hello");
  char *longest = NULL;
  int longestLen;
  for (int i = 0; i < n; i++) {
    switch (arr[i].type) {
      case INT_T: {
          (*sumInt)++;
          break;
        }
      case FLOAT_T: {
          (*sumFloat)++;
          break;
        }
      case WORD_T: {
          int len = strlen(arr[i].value.s);
          if (len > longestLen) {
            longestLen = len;
            longest = arr[i].value.s;
          }
          break;
        }
    }
  }

  printf("Sum of ints: %d\n", *sumInt);
  printf("Sum of ints: %.2f\n", *sumFloat);
  if (longest == NULL) printf("No words\n");
  else {
    printf("Longest word: %s\n", longest);
    printf("Reversed: %s\n", strrev(longest));
  }
}

int main(int argc, char **argv) {
  int len, sumInt = 0;
  float sumFloat = 0;
  scanf("%d", &len);

  char **arr = (char **) malloc(len * STR_MAX * sizeof(char));
  Token *tokens = (Token *) malloc(len * sizeof(Token));

  if (arr == NULL || tokens == NULL) return 1;
  for (int i = 0; i < len; i++) {
    fgets(arr[i], 99, stdin);
    return 0;
    // scanf("%99s", arr[i]);
    printf("%s\n", arr[i]);
    // char *str = arr[i];
    Type type = detectType(arr[i]);
    switch (type) {
      case INT_T: {
          tokens[i].type = INT_T;
          tokens[i].value.i = atoi(arr[i]);
          break;
        }
      case FLOAT_T: {
          tokens[i].type = FLOAT_T;
          tokens[i].value.d = atof(arr[i]);
          break;
        }
      case WORD_T: {
          tokens[i].type = WORD_T;
          // tokens[i].value.s = malloc(strlen(str) + 1);
          tokens[i].value.s = arr[i];
          break;
        }
    }
  }
  analyze(tokens, len, &sumInt, &sumFloat);
  free(arr);
  free(tokens);
  return 0;
}
