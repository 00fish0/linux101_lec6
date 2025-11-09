// file: file_monitor_systemd.c
// 文件监控程序：演示如何使用信号、文件操作和进程控制

#define _POSIX_C_SOURCE 200809L
#include <dirent.h> // 目录操作
#include <signal.h> // 信号处理
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h> // 文件状态
#include <sys/types.h>
#include <time.h> // 时间相关
#include <unistd.h>

#define MONITOR_DIR "/tmp/monitor_test"
#define CHECK_INTERVAL 5

// volatile: 告诉编译器这个变量可能被其他代码修改，不要优化
// sig_atomic_t: 原子类型，保证在信号处理中的安全访问
volatile sig_atomic_t keep_running = 1;

typedef struct {
  char name[256]; 
  time_t mtime; 
} FileInfo;

// 全局数组：存储上次扫描时的文件信息
FileInfo files[1024];
int file_count = 0; // 文件个数

// 信号处理函数：当收到 SIGTERM 或 SIGINT 时，设置 keep_running 为
// 0，使主循环退出
void signal_handler(int sig) {
  if (sig == SIGTERM || sig == SIGINT) {
    keep_running = 0; // 这样主循环就会在下一次检查时退出
  }
}

// 扫描目录并检测文件变化
void scan_directory() {
  DIR *dir;             // 目录指针
  struct dirent *entry; // 目录项（文件信息）
  struct stat st;       // 文件状态结构体
  char path[512];       // 完整文件路径
  int new_count = 0;
  FileInfo new_files[1024]; // 本次扫描的文件信息

  // opendir 打开目录，返回 DIR 指针
  dir = opendir(MONITOR_DIR);
  if (!dir) {
    fprintf(stderr, "Cannot open directory %s\n", MONITOR_DIR);
    return;
  }

  // readdir 读取目录项，返回 NULL 表示到达目录末尾
  while ((entry = readdir(dir)) != NULL) {
    // "." 是当前目录，".." 是父目录，跳过它们
    if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
      continue;
    }

    // 构造完整路径，例如 "/tmp/monitor_test/file.txt"
    snprintf(path, sizeof(path), "%s/%s", MONITOR_DIR, entry->d_name);

    // stat 获取文件信息（大小、权限、修改时间等）
    if (stat(path, &st) < 0) {
      continue;
    }

    // S_ISREG 检查是否是普通文件（不是目录或其他特殊文件）
    if (S_ISREG(st.st_mode)) {
      strncpy(new_files[new_count].name, entry->d_name, 255);
      // st_mtime 是文件最后修改时间
      new_files[new_count].mtime = st.st_mtime;

      // 检查这个文件是否在上次扫描的结果中
      int found = 0;
      for (int i = 0; i < file_count; i++) {
        if (strcmp(files[i].name, entry->d_name) == 0) {
          found = 1;
          // 如果修改时间不同，说明文件被修改过
          if (files[i].mtime != st.st_mtime) {
            printf("File modified: %s\n", entry->d_name);
          }
          break;
        }
      }

      // 如果在旧结果中找不到，说明这是新文件
      if (!found) {
        printf("New file detected: %s\n", entry->d_name);
      }

      new_count++;
    }
  }

  closedir(dir); // 关闭目录

  // 检查是否有文件被删除
  // 遍历旧的文件列表，看新的列表中是否还有它们
  for (int i = 0; i < file_count; i++) {
    int found = 0;
    for (int j = 0; j < new_count; j++) {
      if (strcmp(files[i].name, new_files[j].name) == 0) {
        found = 1;
        break;
      }
    }
    // 如果在新的列表中找不到，说明这个文件被删除了
    if (!found) {
      printf("File deleted: %s\n", files[i].name);
    }
  }

  // memcpy 复制内存：将新的文件列表复制到 files 数组
  memcpy(files, new_files, sizeof(FileInfo) * new_count);
  file_count = new_count; // 更新文件个数
}

int main() {
  // 设置信号处理
  struct sigaction sa;
  sa.sa_handler = signal_handler; // 指定处理函数
  sigemptyset(&sa.sa_mask);       // 初始化信号集为空（不阻塞其他信号）
  sa.sa_flags = 0;                // 使用默认行为
  sigaction(SIGTERM, &sa, NULL);  // 注册 SIGTERM 信号处理
  sigaction(SIGINT, &sa, NULL);   // 注册 SIGINT 信号处理（Ctrl+C）

  // 创建监控目录（如果不存在的话）
  // 0755 是权限：所有者可读写执行，其他用户只读执行
  mkdir(MONITOR_DIR, 0755);

  printf("File monitor started, watching %s\n", MONITOR_DIR);

  // 初始扫描
  scan_directory();

  // 主循环：定期扫描目录
  // keep_running 在信号处理函数中被设置为 0 时，循环退出
  while (keep_running) {
    sleep(CHECK_INTERVAL); // 等待 5 秒
    scan_directory();      // 再次扫描，检测变化
  }

  printf("File monitor stopping\n");
  return 0;
}
