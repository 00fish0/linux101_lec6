// file: loop.c
#include <stdio.h>
#include <unistd.h>

int main() {
  int count = 0;
  printf("Process started, PID: %d, Parent PID: %d\n", getpid(), getppid());

  while (1) {
    printf("Count: %d\n", count++);
    sleep(2); // 每2秒输出一次
  }

  return 0;
}
