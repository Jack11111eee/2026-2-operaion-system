#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  int n = 3; // 创建 3 个子进程，加上父进程共 4 个进程
  for(int i = 0; i < n; i++){
    int pid = fork();
    if(pid < 0){
      printf("fork failed\n");
      exit(1);
    }
    if(pid == 0){
      int mypid = getpid();
      volatile unsigned long sum = 0;
      for(int round = 1; round <= 5; round++){
        for(unsigned long j = 0; j < 20000000UL; j++){
          sum += j;
        }
        printf("[proctest] pid=%d round=%d ticks=%d\n", mypid, round, uptime());
      }
      exit(0);
    }
  }

  int mypid = getpid();
  volatile unsigned long sum = 0;
  for(int round = 1; round <= 5; round++){
    for(unsigned long j = 0; j < 20000000UL; j++){
      sum += j;
    }
    printf("[proctest] pid=%d round=%d ticks=%d\n", mypid, round, uptime());
  }

  for(int i = 0; i < n; i++){
    wait(0);
  }
  exit(0);
}
