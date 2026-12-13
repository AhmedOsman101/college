#include <stdio.h>
#include <string.h>

int main(void) {
  int n;
  printf("Enter the number of bits: ");
  if (scanf("%d", &n) != 1 || n <= 0 || n > 64) return 1;

  char binary[n + 1], onesComplement[n + 1], twosComplement[n + 1];
  int carry = 1;

  printf("Enter the binary number: ");
  /* Bound the input to n chars to prevent buffer overflow */
  char fmt[10];
  sprintf(fmt, "%%%ds", n);
  if (scanf(fmt, binary) != 1 || strlen(binary) != (size_t)n) {
    printf("Error: expected exactly %d bits.\n", n);
    return 1;
  }

  /* 1s complement: flip bits */
  for (int i = 0; i < n; i++) {
    onesComplement[i] = (binary[i] == '0') ? '1' : '0';
  }
  onesComplement[n] = '\0';

  /* 2s complement: ones + 1 (using the carry variable) */
  for (int i = n - 1; i >= 0; i--) {
    if (carry) {
      twosComplement[i] = (onesComplement[i] == '1') ? '0' : '1';
      if (onesComplement[i] == '0') carry = 0;
    } else {
      twosComplement[i] = onesComplement[i];
    }
  }
  twosComplement[n] = '\0';

  printf("Original:  %s\n1s comp:   %s\n2s comp:   %s\n", binary, onesComplement, twosComplement);
  return 0;
}
