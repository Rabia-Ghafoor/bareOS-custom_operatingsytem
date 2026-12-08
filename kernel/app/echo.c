#include <bareio.h>
#include <barelib.h>

byte builtin_echo(char* arg) {
  arg += 4;

  if (*arg == ' ') {
    arg++;
  }

  if (*arg != '\0') {
    kprintf("%s\n", arg);
    return 0;
  }

  byte count = 0;

  while (1) {
    char line[1025];
    int len = 0;

    char c = uart_getc();

    while (c != '\n') {
      if (len < 1024) {
        line[len++] = c;
        count++;
      }
      c = uart_getc();
    }

    line[len] = '\0';

    if (len == 0) {
      return count;
    }

    kprintf("%s\n", line);
  }
}