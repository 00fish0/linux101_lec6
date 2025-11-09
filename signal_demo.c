// file: signal_demo.c
#include <signal.h>
#include <stdio.h>
#include <unistd.h>

void sigint_handler(int sig) {
  signal(SIGINT, sigint_handler);
  printf("\nCaught SIGINT (signal %d)\n", sig);
  printf("Press Ctrl+C again to exit, or Ctrl+\\ to force quit\n");
}

int main() {
  // 注册 SIGINT 处理函数
  signal(SIGINT, sigint_handler);

  printf("Running... Press Ctrl+C to test signal handling\n");
  printf("Press Ctrl+\\ (SIGQUIT) to force quit\n");

  while (1) {
    printf("Working...\n");
    sleep(2);
  }

  return 0;
}
