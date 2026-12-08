

/*
 *  In this file, we will write a 'kprintf' function used for the rest of
 *  the semester.  In is recommended  you  try to make your  function as
 *  flexible as possible to allow you to implement  new features  in the
 *  future.
 *  Use "va_arg(ap, int)" to get the next argument in a variable length
 *  argument list.
 */

#include <bareio.h>
#include <barelib.h>

static void print_decimal(int val) {
    char buf[20];
    int len = 0;

    if (val < 0) {
        uart_putc('-');
        val = -val;
    }

    if (val == 0) {
        uart_putc('0');
        return;
    }

    while (val > 0) {
        buf[len++] = '0' + (val % 10);
        val /= 10;
    }

    for (int i = len - 1; i >= 0; i--) {
        uart_putc(buf[i]);
    }
}

static void print_hex(unsigned long val) {
    char buf[16];
    int len = 0;

    uart_putc('0');
    uart_putc('x');

    if (val == 0) {
        uart_putc('0');
        return;
    }

    while (val > 0) {
        int digit = val % 16;
        buf[len++] = digit < 10 ? '0' + digit : 'a' + digit - 10;
        val /= 16;
    }

    for (int i = len - 1; i >= 0; i--) {
        uart_putc(buf[i]);
    }
}

void kprintf(const char* format, ...) {
    va_list ap;
    va_start(ap, format);

    for (int i = 0; format[i] != '\0'; i++) {
        if (format[i] == '%') {
            i++;

            if (format[i] == 'd') {
                print_decimal(va_arg(ap, int));
            } else if (format[i] == 'x') {
                print_hex(va_arg(ap, unsigned long));
            } else {
                uart_putc('%');
                uart_putc(format[i]);
            }
        } else {
            uart_putc(format[i]);
        }
    }

    va_end(ap);
}