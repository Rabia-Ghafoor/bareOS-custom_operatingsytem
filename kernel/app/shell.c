#include <bareio.h>
#include <barelib.h>
#include <thread.h>

#define PROMPT "bareOS$ "
#define LINE_MAX 1024

byte builtin_hello(char* arg);
byte builtin_echo(char* arg);

static int str_equal(const char *a, const char *b) {
  int i = 0;

  while (a[i] != '\0' && b[i] != '\0') {
    if (a[i] != b[i]) {
      return 0;
    }
    i++;
  }

  return a[i] == '\0' && b[i] == '\0';
}

static uint32 str_len(const char *s) {
  uint32 len = 0;

  while (s[len] != '\0') {
    len++;
  }

  return len;
}

static byte run_thread(byte (*func)(char*), char *line) {
  uint32 tid = create_thread(func, line, str_len(line));

  resume_thread(tid);

  return join_thread(tid);
}

static void ret_to_string(byte ret, char *buf, int *len) {
  char temp[3];
  int temp_len = 0;

  if (ret == 0) {
    buf[0] = '0';
    *len = 1;
    return;
  }

  while (ret > 0) {
    temp[temp_len++] = '0' + (ret % 10);
    ret /= 10;
  }

  *len = 0;

  for (int i = temp_len - 1; i >= 0; i--) {
    buf[(*len)++] = temp[i];
  }
}

static void expand_exit_code(char *line, char *expanded, byte prev_ret) {
  int i = 0;
  int j = 0;

  char ret_buf[3];
  int ret_len = 0;

  ret_to_string(prev_ret, ret_buf, &ret_len);

  while (line[i] != '\0' && j < LINE_MAX) {
    if (line[i] == '$' && line[i + 1] == '?') {
      for (int k = 0; k < ret_len && j < LINE_MAX; k++) {
        expanded[j++] = ret_buf[k];
      }
      i += 2;
    } else {
      expanded[j++] = line[i++];
    }
  }

  expanded[j] = '\0';
}

byte shell(char* arg) {
  byte prev_ret = 0;

  while (1) {
    char line[LINE_MAX + 1];
    char expanded[LINE_MAX + 1];
    char command[LINE_MAX + 1];

    int len = 0;

    kprintf(PROMPT);

    char c = uart_getc();

    while (c != '\n') {
      if (len < LINE_MAX) {
        line[len++] = c;
      }

      c = uart_getc();
    }

    line[len] = '\0';

    if (len == 0) {
      continue;
    }

    expand_exit_code(line, expanded, prev_ret);

    int cmd_len = 0;

    while (expanded[cmd_len] != '\0' && expanded[cmd_len] != ' ') {
      command[cmd_len] = expanded[cmd_len];
      cmd_len++;
    }

    command[cmd_len] = '\0';

    if (cmd_len == 0) {
      continue;
    }

    if (str_equal(command, "hello")) {
      prev_ret = run_thread(&builtin_hello, expanded);
    } else if (str_equal(command, "echo")) {
      prev_ret = run_thread(&builtin_echo, expanded);
    } else {
      kprintf("Unknown command\n");
    }
  }

  return prev_ret;
}