# Linux 101 代码示例

这个目录包含了从讲义中提取的代码示例。

## 编译

Makefile 会自动发现并编译当前目录下的所有 `.c` 文件。

编译所有程序:
```bash
make
```

或者:
```bash
make all
```

查看所有可编译的程序:
```bash
make list
```

编译单个程序:
```bash
make loop
make fork_demo
# ... 等等
```

清理编译产物:
```bash
make clean
```

**优点**: 当你添加新的 `.c` 文件时，不需要修改 Makefile，它会自动被编译！

## 程序说明

### 1. loop
演示进程的基本概念，显示进程PID和父进程PPID，每2秒输出计数。

运行:
```bash
./loop
```

按 `Ctrl+C` 退出。

### 2. fork_demo
演示 fork 系统调用，展示父子进程的创建和执行。

运行:
```bash
./fork_demo
```

### 3. fork_memory
演示 fork 后父子进程的内存隔离，证明修改变量不会相互影响。

运行:
```bash
./fork_memory
```

### 4. signal_demo
演示信号处理，捕获 SIGINT (Ctrl+C) 信号。

运行:
```bash
./signal_demo
```

按 `Ctrl+C` 测试信号处理，按 `Ctrl+\` 强制退出。

### 5. file_monitor_systemd
文件监控服务，监控 `/tmp/monitor_test` 目录的文件变化。

运行:
```bash
./file_monitor_systemd
```

在另一个终端测试:
```bash
mkdir -p /tmp/monitor_test
cd /tmp/monitor_test
echo "test" > file1.txt
sleep 6
echo "modified" >> file1.txt
sleep 6
rm file1.txt
```

### 6. dog
自制的 cat 程序，读取文件并输出到标准输出。

运行:
```bash
./dog <filename>
./dog file1.txt file2.txt  # 可以读取多个文件
```

示例:
```bash
./dog dog.c
./dog Makefile README.md
```

### 7. psinfo
简单的进程信息查看工具，演示如何读取 `/proc` 文件系统。

运行:
```bash
./psinfo              # 列出所有进程
./psinfo 1234         # 查看指定PID的详细信息
./psinfo 1234 5678    # 查看多个进程
./psinfo $$           # 查看当前shell的信息
```

这个程序展示了：
- 如何读取 `/proc/PID/status` 获取进程状态
- 如何读取 `/proc/PID/cmdline` 获取命令行
- "一切皆文件"的理念：进程信息也是文件

### 8. process_control
交互式进程控制演示，创建子进程并用信号控制它。

运行:
```bash
./process_control
```

然后按照菜单提示操作：
- 发送 SIGSTOP 暂停子进程
- 发送 SIGCONT 恢复子进程
- 发送 SIGUSR1 自定义信号
- 发送 SIGINT 请求退出
- 发送 SIGTERM 终止进程
- 发送 SIGKILL 强制杀死
- 查看进程状态

这个程序展示了：
- 如何用 `kill()` 发送信号
- 不同信号的效果
- 信号处理函数的使用
- 进程状态的变化

## 编译选项

使用的编译选项:
- `-Wall -Wextra`: 启用所有警告
- `-O2`: 优化级别2
- `-std=c11`: 使用 C11 标准

## 注意事项

- 某些程序需要按 `Ctrl+C` 来退出
- `file_monitor_systemd` 会创建 `/tmp/monitor_test` 目录
- 所有程序都可以独立运行
