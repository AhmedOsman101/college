#include <stdio.h>
#include <stdbool.h>

int square(int x) {
  return x * x;
}

double celsius2Fahrenheit(double c) {
  return (1.8 * c) + 32; // 9/5 = 1.8
}

bool isPrime(int x) {
  if (x < 2) return false; // 0, 1 and negatives are not prime

  // loop only up to sqrt(x)
  for (int i = 2; i * i <= x; i++) {
    if (x % i == 0) return false;
  }
  return true;
}

char toUpper(char c) {
  if (c >= 'a' && c <= 'z') return c - 32;   // 'a' -> 'A'
  return c;
}

/** Takes an integer number and print its binary representation in reverse order */
void printBinaryReversed(unsigned int v) {
  do {
    putchar('0' + (v & 1u));
    v >>= 1;
  } while (v);
}

unsigned int gcd(unsigned int a, unsigned int b) {
  while (b) {
    unsigned int temp = a % b;
    a = b;
    b = temp;
  }
  return a;
}
