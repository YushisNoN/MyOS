#include "shell.h"
#include "syscall.h"
#include "include/commands.h"

void shell_execute(const char* cmd) {
    if (string_equal(cmd, "")) {
        return;
    }

    if (string_equal(cmd, "help")) {
        command_help();
    }
    else if (string_equal(cmd, "about")) {
        command_about();
    } 
    else if (string_equal(cmd, "clear")) {
        command_clear();
    }
    else if (string_equal(cmd, "uptime")) {
        command_uptime();
    }
    else if (string_equal(cmd, "version")) {
        command_version();
    }
    else if(string_equal(cmd, "exit")) {
        command_exit();
    }
    else {
        user_print("Unknown command: ");
        user_print(cmd);
        user_write('\n');
    }
}