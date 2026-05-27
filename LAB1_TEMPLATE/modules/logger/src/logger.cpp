#include "logger.h"
#include <iostream>
#include <fstream>
#include <ctime>
#include <iomanip>
#include <sstream>

static std::ofstream log_file;
static bool use_console = true;

void log_init(const std::string& filename) {
    if (!filename.empty()) {
        log_file.open(filename, std::ios::app); // дозапись
        if (log_file.is_open()) {
            use_console = false;
        } else {
            // если файл не открылся – остаёмся в консоли
            use_console = true;
        }
    } else {
        use_console = true;
    }
}

void log_message(LogLevel level, const std::string& message) {
    // Формируем строку уровня
    std::string level_str;
    switch (level) {
        case INFO:    level_str = "INFO";    break;
        case WARNING: level_str = "WARNING"; break;
        case ERROR:   level_str = "ERROR";   break;
    }

    // Временная метка: [ГГГГ-ММ-ДД ЧЧ:ММ:СС]
    std::time_t now = std::time(nullptr);
    std::tm* local = std::localtime(&now);
    std::ostringstream time_ss;
    time_ss << std::put_time(local, "%Y-%m-%d %H:%M:%S");

    std::string full_message = "[" + time_ss.str() + "] [" + level_str + "] " + message;

    if (use_console) {
        std::cout << full_message << std::endl;
    } else if (log_file.is_open()) {
        log_file << full_message << std::endl;
    }
}