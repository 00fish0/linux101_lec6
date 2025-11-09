CC = gcc
CFLAGS = -Wall -Wextra -O2 -std=c11
LDFLAGS =

SOURCES = $(wildcard *.c)
PROGRAMS = $(SOURCES:.c=)

# 默认目标：编译所有程序
all: $(PROGRAMS)

# 通用规则：从 .c 文件编译生成可执行文件
%: %.c
# 	@echo "编译 $< -> $@"
	$(CC) $(CFLAGS) -o $@ $< $(LDFLAGS)

clean:
	@echo "清理所有可执行文件..."
	rm -f $(PROGRAMS)

list:
	@echo "当前目录下的 C 程序:"
	@echo "$(PROGRAMS)" | tr ' ' '\n' | sed 's/^/  - /'

.PHONY: all clean list help
