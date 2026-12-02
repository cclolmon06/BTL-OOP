#include "CinemaSystem.h"
#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    CinemaSystem app("data");
    if (!app.loadAllData()) {
        std::cerr << "Không thể khởi tạo dữ liệu hệ thống!\n";
        return 1;
    }
    app.runMainMenu();
    return 0;
}
