#include "Application.h"
#include <exception>
#include <iostream>

int main() {
    try {
        Application application;
        application.run();
    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
