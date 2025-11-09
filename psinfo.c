// file: psinfo.c
// 简单的进程信息查看工具，演示如何读取 /proc 文件系统
#define _POSIX_C_SOURCE 200809L
#include <ctype.h>
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// 检查字符串是否全是数字（用于判断是否是PID目录）
int is_number(const char *str) {
  while (*str) {
    if (!isdigit(*str))
      return 0;
    str++;
  }
  return 1;
}

// 读取进程状态信息
void read_process_status(const char *pid) {
  char path[256];
  char line[256];

  // 构造 /proc/PID/status 文件路径
  snprintf(path, sizeof(path), "/proc/%s/status", pid);

  FILE *fp = fopen(path, "r");
  if (!fp) {
    return; // 进程可能已经退出
  }

  printf("\n===== 进程 %s 的详细信息 =====\n", pid);

  // 读取并显示关键信息
  while (fgets(line, sizeof(line), fp)) {
    // 只显示一些重要的字段
    if (strncmp(line, "Name:", 5) == 0 || strncmp(line, "State:", 6) == 0 ||
        strncmp(line, "Pid:", 4) == 0 || strncmp(line, "PPid:", 5) == 0 ||
        strncmp(line, "Threads:", 8) == 0 || strncmp(line, "VmSize:", 7) == 0 ||
        strncmp(line, "VmRSS:", 6) == 0) {
      printf("%s", line);
    }
  }

  fclose(fp);
}

// 读取进程的命令行
void read_process_cmdline(const char *pid) {
  char path[256];
  char cmdline[1024];

  snprintf(path, sizeof(path), "/proc/%s/cmdline", pid);

  FILE *fp = fopen(path, "r");
  if (!fp) {
    return;
  }

  // cmdline 文件用 \0 分隔参数，我们把它们连接起来
  size_t len = fread(cmdline, 1, sizeof(cmdline) - 1, fp);
  cmdline[len] = '\0';

  // 将 \0 替换为空格
  for (size_t i = 0; i < len; i++) {
    if (cmdline[i] == '\0') {
      cmdline[i] = ' ';
    }
  }

  if (len > 0) {
    printf("命令行: %s\n", cmdline);
  }

  fclose(fp);
}

// 列出所有进程的简要信息
void list_all_processes() {
  DIR *dir = opendir("/proc");
  if (!dir) {
    perror("无法打开 /proc");
    return;
  }

  printf("%-8s %-20s %s\n", "PID", "状态", "名称");
  printf("------------------------------------------------------------\n");

  struct dirent *entry;
  while ((entry = readdir(dir)) != NULL) {
    // 只处理数字命名的目录（这些是进程的PID）
    if (!is_number(entry->d_name)) {
      continue;
    }

    char path[256];
    char line[256];
    char name[256] = "???";
    char state = '?';

    // 读取 /proc/PID/status 获取进程名和状态
    snprintf(path, sizeof(path), "/proc/%s/status", entry->d_name);
    FILE *fp = fopen(path, "r");
    if (fp) {
      while (fgets(line, sizeof(line), fp)) {
        if (strncmp(line, "Name:", 5) == 0) {
          sscanf(line, "Name:\t%s", name);
        } else if (strncmp(line, "State:", 6) == 0) {
          sscanf(line, "State:\t%c", &state);
        }
      }
      fclose(fp);

      printf("%-8s %-20c %s\n", entry->d_name, state, name);
    }
  }

  closedir(dir);
}

int main(int argc, char *argv[]) {
  printf("=== 简单的进程信息查看工具 ===\n");
  printf("这个程序演示如何读取 /proc 文件系统来获取进程信息\n\n");

  if (argc == 1) {
    // 没有参数，列出所有进程
    printf("用法: %s [PID]...\n", argv[0]);
    printf("不带参数时显示所有进程的简要信息\n");
    printf("带PID参数时显示指定进程的详细信息\n\n");

    list_all_processes();

    printf("\n提示: 试试运行 '%s %d' 查看本程序自己的详细信息\n", argv[0],
           getpid());
  } else {
    // 有参数，显示指定进程的详细信息
    for (int i = 1; i < argc; i++) {
      read_process_status(argv[i]);
      read_process_cmdline(argv[i]);
    }
  }

  printf("\n=== /proc 文件系统说明 ===\n");
  printf("- /proc 是一个虚拟文件系统，不占用磁盘空间\n");
  printf("- 每个进程在 /proc 下有一个以 PID 命名的目录\n");
  printf("- /proc/PID/status  - 进程状态信息\n");
  printf("- /proc/PID/cmdline - 进程命令行参数\n");
  printf("- /proc/PID/environ - 进程环境变量\n");
  printf("- /proc/cpuinfo     - CPU 信息\n");
  printf("- /proc/meminfo     - 内存信息\n");

  return 0;
}
