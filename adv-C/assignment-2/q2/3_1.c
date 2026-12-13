#include <stdio.h>
int main() {
  int n; // variable declaration
  printf("Enter the number of bits do you want to enter: ");
  scanf("%d", &n);
  char binary[n + 1]; // binary array declaration;
  char onesComplement[n + 1]; // onesComplement array declaration
  char twosComplement[n + 1]; // twosComplement array declaration
  int carry = 1; // variable initialization
  printf("Enter the binary number: ");
  scanf("%s", binary);
  printf("%s\n", binary);

  /* 1s complement: flip bits */
  for (int i = 0; i < n; i++) {
    onesComplement[i] = (binary[i] == '0') ? '1' : '0';
  }
  onesComplement[n] = '\0';
  printf("The one's complement of the binary number is: %s\n", onesComplement);


  // Finding twosComplement in C
  for (int i = n - 1; i >= 0; i--) {
    if (onesComplement[i] == '1' && carry == 1) {
      twosComplement[i] = '0';
    } else if (onesComplement[i] == '0' && carry == 1) {
      twosComplement[i] = '1';
      carry = 0;
    } else {
      twosComplement[i] = onesComplement[i];
    }
  }
  twosComplement[n] = '\0';
  printf("The two's complement of the binary number is: %s\n", twosComplement);
  return 0;
}
