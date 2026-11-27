#include "CinemaSystem.h"
#include <iostream>

int main() {
    CinemaSystem app("data");
    if (!app.loadAllData()) {
        std::cerr << "Khong the khoi tao du lieu he thong!\n";
        return 1;
    }
    app.runMainMenu();
    return 0;
}
