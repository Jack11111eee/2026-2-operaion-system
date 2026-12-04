#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(void)
{
  halt();
  printf("should not reach here\n");
  exit(0);
}
