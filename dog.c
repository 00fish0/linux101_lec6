// file: dog.c
// A simple cat implementation
#include <stdio.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
      fprintf(stderr, "Usage: %s <file1> [file2] ...\n", argv[0]);
      return 1;
    }

    for (int i = 1; i < argc; i++) {
      FILE *fp = fopen(argv[i], "r");

      int ch;
      while ((ch = fgetc(fp)) != EOF) {
        putchar(ch);
      }

      fclose(fp);
    }

  return 0;
}
