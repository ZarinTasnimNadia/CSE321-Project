#include "kernel/types.h"
#include "user/user.h"

static int
parse_positive_int(const char *s)
{
  if (s == 0 || s[0] == '\0')
    return -1;
  int val = 0;
  for (int i = 0; s[i] != '\0'; i++) {
    if (s[i] < '0' || s[i] > '9')
      return -1;
    if (val > (2147483647 - (s[i] - '0')) / 10)
      return -1;
    val = val * 10 + (s[i] - '0');
  }
  return val > 0 ? val : -1;
}

int
main(int argc, char *argv[])
{
  if (argc != 2) {
    printf("Usage: psinfo <pid>\n");
    exit(1);
  }

  int pid = parse_positive_int(argv[1]);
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
