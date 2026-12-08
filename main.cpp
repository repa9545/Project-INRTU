#include "SnakeNav.h"
#include <windows.h>

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    SnakeNav simulator;
    simulator.Run();
    return 0;
}
