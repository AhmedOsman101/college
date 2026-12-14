#include <stdio.h>
#include <string.h>

void onesComplement(char *str, char *out) {
  int len = strlen(str);
  for (int i = 0; i < len; i++) {
    out[i] = str[i] == '0' ? '1' : '0';
  }
  out[len] = '\0';
}

void twosComplement(const char *ones, char *out) {
  int len = strlen(ones);
  int carry = 1;

  // add 1
  strcpy(out, ones);
  for (int i = len - 1; i >= 0 && carry; i--) {
    // 1 + 1 = 10: keep 0, carry 1
    if (out[i] == '1') out[i] = '0';
    else {
      out[i] = '1'; // 0 + 1 = 1: carry stops
      carry = 0;
    }
  }
}

int isValidBinary(const char *str) {
  if (*str == '\0') return 0;
  for (int i = 0; str[i]; i++) {
    if (str[i] != '0' && str[i] != '1') return 0;
  }
  return 1;
}

int main(int argc, char **argv) {
  char input[65];

  if (argc == 2) {
    if (strlen(argv[1]) >= sizeof(input)) {
      printf("Number too long (max 64 bits)\n");
      return 1;
    }

    strcpy(input, argv[1]);
  } else {
    printf("Enter the binary number: ");
    scanf("%64s", input);
  }

  if (!isValidBinary(input)) {
    printf("Not a binary number\n");
    return 1;
  }

  char ones[65], twos[65];
  onesComplement(input, ones);
  twosComplement(ones, twos);

  printf("Binary:           %s\n", input);
  printf("One's complement: %s\n", ones);
  printf("Two's complement: %s\n", twos);

  return 0;
}
