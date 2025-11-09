// file: process_control.c
// 演示进程控制：创建子进程并用信号控制它
#define _POSIX_C_SOURCE 200809L
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

volatile sig_atomic_t child_running = 1;
volatile sig_atomic_t pause_count = 0;

// 子进程的信号处理函数
void child_signal_handler(int sig) {
  if (sig == SIGINT) {
    printf("\n[子进程] 收到 SIGINT，准备退出\n");
    child_running = 0;
  } else if (sig == SIGUSR1) {
    pause_count++;
    printf("\n[子进程] 收到 SIGUSR1 信号 (第 %d 次)\n", pause_count);
  }
}

// 子进程的工作函数
void child_process() {
  // 设置信号处理
  struct sigaction sa;
  sa.sa_handler = child_signal_handler;
  sigemptyset(&sa.sa_mask);
  sa.sa_flags = 0;
  sigaction(SIGINT, &sa, NULL);
  sigaction(SIGUSR1, &sa, NULL);

  printf("[子进程] 我的 PID 是 %d\n", getpid());
  printf("[子进程] 我的父进程 PID 是 %d\n", getppid());
  printf("[子进程] 开始工作循环...\n");

  int count = 0;
  while (child_running) {
    printf("[子进程] 工作中... 计数: %d\n", count++);
    sleep(2);
  }

  printf("[子进程] 工作结束，退出\n");
  exit(0);
}

// 显示菜单
void show_menu(pid_t child_pid) {
  printf("\n=================================\n");
  printf("进程控制演示菜单\n");
  printf("子进程 PID: %d\n", child_pid);
  printf("=================================\n");
  printf("1. 发送 SIGSTOP - 暂停子进程\n");
  printf("2. 发送 SIGCONT - 恢复子进程\n");
  printf("3. 发送 SIGUSR1 - 自定义信号\n");
  printf("4. 发送 SIGINT  - 请求子进程退出\n");
  printf("5. 发送 SIGTERM - 终止子进程\n");
  printf("6. 发送 SIGKILL - 强制杀死子进程\n");
  printf("7. 查看子进程状态 (ps)\n");
  printf("0. 退出程序\n");
  printf("=================================\n");
  printf("请选择 (0-7): ");
  fflush(stdout);
}

int main() {
  printf("=== 进程控制演示程序 ===\n\n");

  // 创建子进程
  pid_t child_pid = fork();

  if (child_pid < 0) {
    perror("fork 失败");
    return 1;
  }

  if (child_pid == 0) {
    // 子进程执行工作循环
    child_process();
    return 0; // 不会执行到这里
  }

  // 父进程：控制子进程
  printf("[父进程] 我的 PID 是 %d\n", getpid());
  printf("[父进程] 创建了子进程，PID 是 %d\n", child_pid);
  printf("[父进程] 现在可以通过菜单控制子进程\n");

  sleep(1); // 让子进程先输出一些信息

  int choice;
  int child_exited = 0;

  while (!child_exited) {
    show_menu(child_pid);

    if (scanf("%d", &choice) != 1) {
      // 清空输入缓冲区
      int c;
      while ((c = getchar()) != '\n' && c != EOF)
        ;
      printf("无效输入，请输入数字 0-7\n");
      continue;
    }

    switch (choice) {
    case 1:
      printf("\n[父进程] 发送 SIGSTOP 暂停子进程...\n");
      if (kill(child_pid, SIGSTOP) == 0) {
        printf("[父进程] 信号已发送，子进程应该暂停了\n");
      } else {
        perror("[父进程] 发送信号失败");
      }
      break;

    case 2:
      printf("\n[父进程] 发送 SIGCONT 恢复子进程...\n");
      if (kill(child_pid, SIGCONT) == 0) {
        printf("[父进程] 信号已发送，子进程应该恢复运行了\n");
      } else {
        perror("[父进程] 发送信号失败");
      }
      break;

    case 3:
      printf("\n[父进程] 发送 SIGUSR1 自定义信号...\n");
      if (kill(child_pid, SIGUSR1) == 0) {
        printf("[父进程] 信号已发送\n");
      } else {
        perror("[父进程] 发送信号失败");
      }
      break;

    case 4:
      printf("\n[父进程] 发送 SIGINT 请求子进程退出...\n");
      if (kill(child_pid, SIGINT) == 0) {
        printf("[父进程] 信号已发送，等待子进程退出...\n");
        int status;
        waitpid(child_pid, &status, 0);
        printf("[父进程] 子进程已退出\n");
        child_exited = 1;
      } else {
        perror("[父进程] 发送信号失败");
      }
      break;

    case 5:
      printf("\n[父进程] 发送 SIGTERM 终止子进程...\n");
      if (kill(child_pid, SIGTERM) == 0) {
        printf("[父进程] 信号已发送，等待子进程退出...\n");
        int status;
        waitpid(child_pid, &status, 0);
        if (WIFSIGNALED(status)) {
          printf("[父进程] 子进程被信号 %d 终止\n", WTERMSIG(status));
        }
        child_exited = 1;
      } else {
        perror("[父进程] 发送信号失败");
      }
      break;

    case 6:
      printf("\n[父进程] 发送 SIGKILL 强制杀死子进程...\n");
      printf("[父进程] 注意：SIGKILL 无法被捕获，子进程会立即终止\n");
      if (kill(child_pid, SIGKILL) == 0) {
        printf("[父进程] 信号已发送，等待子进程退出...\n");
        int status;
        waitpid(child_pid, &status, 0);
        if (WIFSIGNALED(status)) {
          printf("[父进程] 子进程被信号 %d 强制终止\n", WTERMSIG(status));
        }
        child_exited = 1;
      } else {
        perror("[父进程] 发送信号失败");
      }
      break;

    case 7:
      printf("\n[父进程] 查看子进程状态:\n");
      char cmd[128];
      snprintf(cmd, sizeof(cmd), "ps -p %d -o pid,stat,cmd", child_pid);
      system(cmd);
      printf("\n状态说明:\n");
      printf("  R - 运行中\n");
      printf("  S - 睡眠中 (可中断)\n");
      printf("  T - 已停止 (被 SIGSTOP 暂停)\n");
      printf("  Z - 僵尸进程\n");
      break;

    case 0:
      printf("\n[父进程] 准备退出...\n");
      // 检查子进程是否还在运行
      if (kill(child_pid, 0) == 0) {
        printf("[父进程] 子进程还在运行，发送 SIGTERM 终止它\n");
        kill(child_pid, SIGTERM);
        waitpid(child_pid, NULL, 0);
      }
      printf("[父进程] 退出\n");
      child_exited = 1;
      break;

    default:
      printf("\n无效选择，请输入 0-7\n");
    }

    if (!child_exited && choice >= 1 && choice <= 6) {
      sleep(1); // 给子进程一点时间响应
    }
  }

  printf("\n=== 程序说明 ===\n");
  printf("这个程序演示了如何使用信号控制进程:\n");
  printf("- SIGSTOP/SIGCONT: 暂停和恢复进程执行\n");
  printf("- SIGUSR1/SIGUSR2: 用户自定义信号\n");
  printf("- SIGINT/SIGTERM: 请求进程正常退出\n");
  printf("- SIGKILL: 强制终止进程（无法被捕获）\n");
  printf("\n可以在另一个终端用 'ps aux | grep process_control' 观察进程状态\n");

  return 0;
}
