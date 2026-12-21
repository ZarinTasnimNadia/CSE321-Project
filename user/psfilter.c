#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  int state;
  int count;

  if (argc != 2) {
    printf("Usage: psfilter <state>\n");
    printf("1 - USED\n");
    printf("2 - SLEEPING\n");
    printf("3 - RUNNABLE\n");
    printf("4 - RUNNING\n");
    printf("5 - ZOMBIE\n");
    exit(1);
  }

  // A valid state is exactly one character, from '1' to '5'.
  if (strlen(argv[1]) != 1 || argv[1][0] < '1' || argv[1][0] > '5') {
    printf("Error: Invalid process state.\n");
    exit(1);
  }

  state = argv[1][0] - '0'; // turn the character '2' into the number 2
  count = psfilter(state);

  if (count < 0) {
    printf("Error: Invalid process state.\n");
    exit(1);
  }
  if (count == 0)
    printf("No matching processes found.\n");
  printf("Total matching processes: %d\n", count);

  exit(0);
}
