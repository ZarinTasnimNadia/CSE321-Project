#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  int pid;

  printf("=== Testing pscount ===\n");
  printf("Total allocated processes: %d\n\n", pscount());

  printf("=== Testing psstat ===\n");
  psstat();
  printf("\n");

  printf("=== Testing psinfo (PID 1) ===\n");
  if (psinfo(1) < 0)
    printf("Error: Process not found.\n");
  printf("\n");

  printf("=== Testing psfilter (SLEEPING = 2) ===\n");
  int c = psfilter(2);
  if (c < 0)
    printf("Error: Invalid process state.\n");
  else
    printf("Total matching processes: %d\n", c);
  printf("\n");

  printf("=== Testing with a forked child ===\n");
  pid = fork();
  if (pid < 0) {
    printf("fork failed\n");
    exit(1);
  }
  if (pid == 0) {
    sleep(20);
    exit(0);
  } else {
    sleep(5);
    printf("Child PID: %d\n", pid);
    psinfo(pid);
    printf("\nStats while child is sleeping:\n");
    psstat();
    wait(0);
    printf("\nStats after child exited:\n");
    psstat();
  }

  exit(0);
}