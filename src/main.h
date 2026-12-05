#pragma once
#include <Arduino.h>

#define BUFFER_SIZE 64

void printPrompt();
void clear_terminal();
int getFreeRam();

enum Console_mode : uint8_t {

    console_shell,
    console_basic

};

extern Console_mode console_mode;