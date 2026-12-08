# main.cpp
#include <iostream>
#include <windows.h>
#include <conio.h>
#include "SnakeNav.h"

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    
    SnakeNav game;
    game.Run();
    
    return 0;
}
