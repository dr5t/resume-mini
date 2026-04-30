#ifndef CONSOLEUTILS_HPP
#define CONSOLEUTILS_HPP

#include <iostream>
#include <string>
#include <thread>
#include <chrono>

namespace ConsoleUtils {
    const std::string RESET = "\033[0m";
    const std::string NEON_PINK = "\033[38;5;198m";
    const std::string NEON_CYAN = "\033[38;5;51m";
    const std::string NEON_GREEN = "\033[38;5;82m";
    const std::string NEON_YELLOW = "\033[38;5;226m";
    const std::string NEON_PURPLE = "\033[38;5;165m";
    const std::string NEON_ORANGE = "\033[38;5;214m";
    const std::string NEON_RED = "\033[38;5;196m";

    inline void typingEffect(const std::string& text, int delayMs = 30) {
        for (char c : text) {
            std::cout << c << std::flush;
            std::this_thread::sleep_for(std::chrono::milliseconds(delayMs));
        }
    }

    inline void printNeon(const std::string& text, const std::string& color, bool typing = false, int delayMs = 30) {
        std::cout << color;
        if (typing) {
            typingEffect(text, delayMs);
        } else {
            std::cout << text;
        }
        std::cout << RESET;
    }

    inline void printGradient(const std::string& text, const std::vector<std::string>& colors) {
        if (colors.empty()) {
            std::cout << text;
            return;
        }
        for (size_t i = 0; i < text.length(); ++i) {
            std::cout << colors[i % colors.size()] << text[i];
        }
        std::cout << RESET;
    }
}

#endif
