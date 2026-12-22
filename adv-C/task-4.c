#include <stdio.h>

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define SQUARE(x) ((x) * (x))

#define SWAP(a, b) \
  do {             \
    int tmp = (a); \
    (a) = (b);     \
    (b) = tmp;     \
  } while (0)

#define PRINT_VAR(x) printf(#x " = %d\n", (x))

#define MAX_SIZE 100

#if MAX_SIZE <= 0
#error "MAX_SIZE must be greater than 0"
#endif

#ifdef DEBUG
#define LOG(msg) printf("[%s:%d] %s\n", __FILE__, __LINE__, msg)
#else
#define LOG(msg) ((void)0)
#endif

static void safe_macros(void) {
  int a, b;
  if (scanf("%d %d", &a, &b) != 2) return;

  printf("Max: %d\n", MAX(a, b));
  printf("Min: %d\n", MIN(a, b));
  printf("Square of sum: %d\n", SQUARE(a + b));
}

static void swap_and_print(void) {
  int x, y;
  if (scanf("%d %d", &x, &y) != 2) return;

  PRINT_VAR(x);
  PRINT_VAR(y);
  SWAP(x, y);
  PRINT_VAR(x);
  PRINT_VAR(y);
}

static void debug_logger(void) {
  int n, numbers[MAX_SIZE], sum = 0;

  LOG("Reading numbers");
  if (scanf("%d", &n) != 1 || n < 0 || n > MAX_SIZE) return;

  for (int i = 0; i < n; i++) {
    if (scanf("%d", &numbers[i]) != 1) return;
    sum += numbers[i];
  }
  LOG("Sum calculated");

  printf("Sum = %d\n", sum);
}

int main(void) {
  puts("--- 1. Safe macros ---");
  safe_macros();

  puts("--- 2. Swap and print ---");
  swap_and_print();

  puts("--- 3. Debug logger ---");
  debug_logger();

  return 0;
}