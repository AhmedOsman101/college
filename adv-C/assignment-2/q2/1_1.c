#include <pthread.h>
#include <stdio.h>
#include <stdint.h>

static int nums[] = {5, 6, 7};

static void *work(void *arg) {
  int id = *(int *)arg;
  int n = nums[id];
  long f = 1;
  for (int i = 2; i <= n; i++) f *= i;
  printf("I am thread %d: Factorial of %d = %ld\n", id + 1, n, f);
  return NULL;
}

int main(void) {
  pthread_t t[3];
  int ids[3] = {0, 1, 2};
  for (int i = 0; i < 3; i++) pthread_create(&t[i], NULL, work, &ids[i]);
  for (int i = 0; i < 3; i++) pthread_join(t[i], NULL);
  return 0;
}
