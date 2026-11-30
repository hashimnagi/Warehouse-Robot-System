#pragma once
#include <iostream>
#include <cstdio>
#include <iomanip>
#include <string>
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <io.h>
#else
#include <unistd.h>
#endif

namespace ConsoleUI {
    // Color is optional; redirected output stays readable as plain text.
    inline bool colorEnabled() {
        static bool enabled = []() {
#ifdef _WIN32
            if (!_isatty(_fileno(stdout))) return false;
            HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
            DWORD mode = 0;
            return GetConsoleMode(handle, &mode) &&
                SetConsoleMode(handle, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
#else
            return isatty(STDOUT_FILENO) != 0;
#endif
        }();
        return enabled;
    }
    inline const char* paint(const char* code) { return colorEnabled() ? code : ""; }
    inline void rule() {
        std::cout << paint("\033[36m") << std::string(92, '-') << paint("\033[0m") << std::endl;
    }
    inline void heading(const std::string& title, const std::string& subtitle = "") {
        std::cout << std::endl;
        rule();
        std::cout << paint("\033[1;36m") << "  WAREHOUSE / " << title << paint("\033[0m") << std::endl;
        if (!subtitle.empty()) std::cout << "  " << subtitle << std::endl;
        rule();
    }
    inline void option(const std::string& command, const std::string& description, int width = 41) {
        std::cout << "  " << paint("\033[1;36m") << std::left << std::setw(width) << command
                  << paint("\033[0m") << description << std::endl << std::right;
    }
    inline void prompt(const std::string& text) {
        std::cout << paint("\033[1;36m") << text << paint("\033[0m");
    }
    inline void result(bool success, const std::string& reason) {
        std::cout << paint(success ? "\033[32m" : "\033[31m")
                  << (success ? "[OK] " : "[REJECTED] ") << paint("\033[0m") << reason << std::endl;
    }
}
