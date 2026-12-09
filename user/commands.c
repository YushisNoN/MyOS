#include "include/commands.h"
#include "include/syscall.h"

int string_equal(const char* a, const char* b) {
    while (*a && *b) {
        if (*a != *b) {
            return 0;
        }
        a++;
        b++;
    }

    return *a == *b;
}

void command_help(void) {
    user_print("Available commands:\n");
    user_print("help    - show commands\n");
    user_print("about   - about MyOS\n");
    user_print("clear   - clear screen\n");
    user_print("uptime  - show uptime\n");
    user_print("version - show version\n");
    user_print("exit    - finished user main process\n");
}

void command_about(void) {
    user_print("MyOS\n");
    user_print("Modular x86 operating system.\n");
}

void command_clear(void) {
    user_clear();
}

static void print_uint(unsigned int n) {
    char digits[10];
    int i = 0;

    if (n == 0) {
        user_write('0');
        return;
    }

    while (n > 0) {
        digits[i++] = '0' + n % 10;
        n /= 10;
    }

    while (i > 0) {
        user_write(digits[--i]);
    }
}

void command_uptime(void) {
    user_print("Uptime: ");
    print_uint(user_uptime());
    user_print(" seconds\n");
}

void command_version(void) {
    user_print("MyOS v0.1\n");
}

void command_exit(void) {
    user_exit();
}