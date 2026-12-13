#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define __STR__(x) #x
#define STR(x) __STR__(x)

int onesComplement(char *str) {
  int len = strlen(str);
  char buf[len + 1];
  for (int i = 0; i < len; i++) {
    buf[i] = str[i] == '0' ? '1' : '0';
  }
  buf[len] = '\0';
  return atoi(str);
}

int twosComplement(int num) {
  char bin[65];
  sprintf(bin, "%d", num);
  int len = strlen(bin);

  // add 1
  int carry = 1;
  for (int i = len - 1; i >= 0; i--) {
    if (bin[i] == '0') {
      bin[i] = '1';
      carry = 0;
    } else {
      bin[i] = '0';  // '1' + 1 = 0, carry stays
    }
  }

  return atoi(bin);
}

int main(int argc, char **argv) {
  int len;
  if (argc == 2) {
    char *buf = argv[1];
    len = strlen(buf);
  } else {
    printf("Enter the number of bits: ");
    if (scanf("%d", &len) != 1 || len <= 0 || len > 64) return 1;
    getchar(); // clear the newline

    char buf[len + 1];
    printf("Enter the binary number: ");
    fgets(buf, sizeof(buf), stdin);
  }

  int ones, twos;
}
