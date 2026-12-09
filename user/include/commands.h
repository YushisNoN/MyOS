#pragma once

#ifndef COMMANDS_H
#define COMMANDS_H
int string_equal(const char* a, const char* b);

void command_help(void);
void command_about(void);
void command_clear(void);
void command_uptime(void);
void command_version(void);
void command_exit(void);

#endif