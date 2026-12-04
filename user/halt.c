#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(void)
{
  printf("halt: shutting down...\n");
  halt();
  printf("should not reach here\n");
  exit(0);
}