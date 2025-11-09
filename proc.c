#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>

// 最大路径长度
#define MAX_PATH 256
// 缓冲区大小
#define BUFFER_SIZE 4096

/**
 * @brief 读取并打印进程的状态信息
 * @param pid 进程ID
 */
void print_status_info(pid_t pid) {
  char path[MAX_PATH];
  char buffer[BUFFER_SIZE];
  FILE *fp;

  // 构造 /proc/<PID>/status 路径
  snprintf(path, MAX_PATH, "/proc/%d/status", pid);

  fp = fopen(path, "r");
  // file pointer
  if (fp == NULL) {
    perror("Error opening status file");
    return;
  }

  printf("\n--- 状态信息 (%s) ---\n", path);
  // 逐行读取并打印文件内容
  while (fgets(buffer, BUFFER_SIZE, fp) != NULL) {
    // 仅打印一些关键信息，可以根据需要调整
    if (strstr(buffer, "Name:") || strstr(buffer, "State:") ||
        strstr(buffer, "VmSize:") || strstr(buffer, "PPid:")) {
      printf("%s", buffer);
    }
  }

  fclose(fp);
}

/**
 * @brief 读取并打印进程的命令行参数
 * @param pid 进程ID
 */
void print_cmdline_info(pid_t pid) {
  char path[MAX_PATH];
  char buffer[BUFFER_SIZE];
  ssize_t bytes_read;
  int i;

  // 构造 /proc/<PID>/cmdline 路径
  snprintf(path, MAX_PATH, "/proc/%d/cmdline", pid);

  // 以二进制方式打开，因为参数之间可能用 \0 分隔
  FILE *fp = fopen(path, "rb");
  if (fp == NULL) {
    perror("Error opening cmdline file");
    return;
  }

  // 读取整个 cmdline 文件
  bytes_read = fread(buffer, 1, BUFFER_SIZE - 1, fp);
  fclose(fp);

  if (bytes_read > 0) {
    buffer[bytes_read] = '\0'; // 确保字符串结束

    printf("\n--- 命令行参数 (%s) ---\n", path);
    // /proc/<PID>/cmdline 中的参数通常以 \0 分隔
    // 将 \0 替换为空格以便打印
    for (i = 0; i < bytes_read; i++) {
      if (buffer[i] == '\0') {
        buffer[i] = ' ';
      }
    }
    printf("Command: %s\n", buffer);
  } else {
    printf("\n--- 命令行参数 (%s) ---\n", path);
    printf("Command: (No arguments or permission denied)\n");
  }
}

int main(int argc, char *argv[]) {
  pid_t pid;

  if (argc != 2) {
    fprintf(stderr, "Usage: %s <PID>\n", argv[0]);
    return EXIT_FAILURE;
  }

  // 将命令行参数转换为整数PID
  pid = (pid_t)atoi(argv[1]);

  if (pid <= 0) {
    fprintf(stderr, "Invalid PID: %s\n", argv[1]);
    return EXIT_FAILURE;
  }

  printf("Attempting to get info for PID: %d\n", pid);

  // 打印状态信息
  print_status_info(pid);

  // 打印命令行参数
  print_cmdline_info(pid);

  return EXIT_SUCCESS;
}