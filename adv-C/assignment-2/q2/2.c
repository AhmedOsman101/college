#include <stdio.h>
#include <errno.h>
#include <string.h>

int main() {
  FILE *fp;
  fp = fopen("FILE.txt", "r");

  // Value of errno: 2
  printf("Value of errno: %d\n", errno);

  // The error message is: No such file or directory
  printf("The error message is: %s\n", strerror(errno));

  // Message from perror: No such file or directory
  perror("Message from perror");
  return 0;
}
