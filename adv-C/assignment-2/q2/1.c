#include <pthread.h>
#include <stdio.h>
#include <string.h>

#define THREAD_COUNT 3

void *worker(void *arg) {
  int id = * (int *) arg;
  int n = 5 + id;
  long f = 1;

  for (int i = 2; i <= n; i++) f *= i;
  printf("I am thread %d: Factorial of %d = %ld\n", id + 1, n, f);

  return NULL;
}

int main() {
  pthread_t threads[THREAD_COUNT];
  int ids[THREAD_COUNT];

  for (int i = 0; i < THREAD_COUNT; i++) {
    ids[i] = i;
    int err = pthread_create(&threads[i], NULL, worker, &ids[i]);
    if (err != 0) {
      fprintf(stderr, "pthread_create: %s\n", strerror(err));
      return 1;
    }
  }

  for (int i = 0; i < THREAD_COUNT; i++) {
    pthread_join(threads[i], NULL);
  }

  return 0;
}
