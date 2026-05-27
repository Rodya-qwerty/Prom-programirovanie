#include "ui.h"
#include "logger.h"
#include <iostream>
#include <string>
#include <cstdlib>   // для system

int main() {
    system("chcp 65001 > nul");   // переключение консоли на UTF-8

    log_init();  // логирование в консоль
    
    std::string path;
    std::cout << "Введите путь к текстовому файлу: ";
    std::getline(std::cin, path);

    if (path.empty()) {
        log_message(LogLevel::ERROR, "Путь не указан");  // используем LogLevel::ERROR
        return 1;
    }

    run_analysis(path);
    return 0;
}