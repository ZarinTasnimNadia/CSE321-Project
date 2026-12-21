#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  if (argc != 2) {
    printf("Usage: psinfo <pid>\n");
    exit(1);
  }
  
  if (strlen(argv[1]) > 9) {
    printf("Error: Invalid PID.\n");
    exit(1);
  }


  for (int i = 0; argv[1][i] != '\0'; i++) {
    if (argv[1][i] < '0' || argv[1][i] > '9') {
      printf("Error: Invalid PID.\n");
      exit(1);
    }
  }

  int pid = atoi(argv[1]);
  if (pid <= 0) {
    printf("Error: Invalid PID.\n");
    exit(1);
  }

  if (psinfo(pid) < 0) {
    printf("Error: Process not found.\n");
    exit(1);
  }

  exit(0);
}
