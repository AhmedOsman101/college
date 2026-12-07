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
  int dots = 0;
  int len = strlen(str);
  for (int i = 0; i < len; i++) {
    if (isdigit((unsigned char)str[i])) continue;
    // a float is digits '.' digits, with exactly one dot
    if (str[i] == '.' && dots == 0 && i > 0 && i < len - 1 &&
        isdigit((unsigned char)str[i - 1]) && isdigit((unsigned char)str[i + 1])) {
      dots++;
      continue;
    }
    return WORD_T;
  }

  return dots == 0 ? INT_T : FLOAT_T;
}

char *strrev(char *str) {
  int len = strlen(str);
  for (int i = 0, j = len - 1; i < j; i++, j--) {
    char tmp = str[i];
    str[i] = str[j];
    str[j] = tmp;
  }
  return str;
}

void analyze(Token *arr, int n, int *sumInt, float *sumFloat) {
  char *longest = NULL;
  int longestLen = 0;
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
  printf("Sum of floats: %.2f\n", *sumFloat);
  if (longest == NULL) printf("No words\n");
  else {
    printf("Longest word: %s\n", longest);
    printf("Reversed: %s\n", strrev(longest));
  }
}

int main(int argc, char **argv) {
  int len;
  while (scanf("%d", &len) == 1) {
    int sumInt = 0;
    float sumFloat = 0;
    char (*arr)[STR_MAX] = malloc(len * sizeof *arr);
    Token *tokens = malloc(len * sizeof *tokens);

    if (arr == NULL || tokens == NULL) return 1;
    for (int i = 0; i < len; i++) {
      if (scanf("%99s", arr[i]) != 1) return 1;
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
            tokens[i].value.s = arr[i];
            break;
          }
      }
    }
    analyze(tokens, len, &sumInt, &sumFloat);
    free(arr);
    free(tokens);
  }
  return 0;
}
