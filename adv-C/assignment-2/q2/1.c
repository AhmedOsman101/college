#include <pthread.h>
#include <stdio.h>
#include <string.h>

#define THREAD_COUNT 3

// Define a struct for storing input and output
typedef struct {
  int n;
  long result;
} Task;

void *worker(void *arg) {
  Task *task = arg;
  task->result = 1;

  for (int i = 2; i <= task->n; i++) task->result *= i;

  return NULL;
}

int main() {
  pthread_t threads[THREAD_COUNT];
  // threads can finish in random order depending on the scheduler
  // store the results in the array to print them in order
  Task tasks[THREAD_COUNT];

  for (int i = 0; i < THREAD_COUNT; i++) {
    tasks[i].n = 5 + i;
    int err = pthread_create(&threads[i], NULL, worker, &tasks[i]);
    if (err != 0) {
      fprintf(stderr, "pthread_create: %s\n", strerror(err));
      return 1;
    }
  }

  for (int i = 0; i < THREAD_COUNT; i++) {
    pthread_join(threads[i], NULL);
    printf(
      "I am thread %d: Factorial of %d = %ld\n",
      i + 1, tasks[i].n, tasks[i].result
    );
  }

  return 0;
}
