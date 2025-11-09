// file: fork_memory.c
#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>

int main() {
  int shared_var = 100;
  printf("Before fork, shared_var = %d\n", shared_var);

  pid_t pid = fork();

  if (pid == 0) {
    // 子进程修改变量
    shared_var = 200;
    printf("Child: shared_var = %d\n", shared_var);
  } else {
    sleep(1); // 等待子进程先执行
    printf("Parent: shared_var = %d\n", shared_var);
  }

  return 0;
}
