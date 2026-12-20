#include "kernel/types.h"
#include "user/user.h"

int main(int argc, char *argv[])
{
  if(argc > 2){
    printf("Too many args given\n");
  } else if(argc < 2){
    printf("No args given\n");
  } else {
    int n = atoi(argv[1]);
    if(n <= 0){
      printf("Invalid arg\n");
    } else {
      sleep(n);
    }
  }
  exit(0);
}
