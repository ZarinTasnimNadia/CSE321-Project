#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  if (argc != 2) {
    printf("Usage: pstest <1-5>\n");
    exit(1);
  }

  if (strlen(argv[1]) != 1 || argv[1][0] < '1' || argv[1][0] > '5') {
    printf("Error: Number of children must be between 1 and 5.\n");
    exit(1);
  }

  int n = argv[1][0] - '0';
  int created = 0;

  printf("Creating %d child processes...\n", n);

  for (int i = 0; i < n; i++) {
    int pid = fork();
    if (pid < 0) {
      printf("Error: fork failed.\n");
      break;
    }
    if (pid == 0) {
      printf("Child created. PID: %d\n", getpid());
      sleep(200);
      exit(0);
    }
    created++;
  }

  for (int i = 0; i < created; i++) {
    wait(0);
  }

  if (created == n) {
    printf("All child processes have terminated.\n");
    exit(0);
  }
  exit(1);
}
