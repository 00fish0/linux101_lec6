// file: fork_demo.c
#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>

int main() {
  pid_t pid;
  printf("Before fork, PID: %d\n", getpid());

  pid = fork();

  if (pid < 0) {
    // fork 失败
    return 1;
  } else if (pid == 0) {
    // 子进程
    printf("I am child process, PID: %d, Parent PID: %d\n", getpid(),
           getppid());
  } else {
    // 父进程
    printf("I am parent process, PID: %d, Child PID: %d\n", getpid(), pid);
  }

  printf("This line is executed by both parent and child\n");
  return 0;
}
