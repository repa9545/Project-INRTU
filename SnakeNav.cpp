# SnakeNav.cpp
#include "SnakeNav.h"
#include <vector>
#include <windows.h>
#include <conio.h>
#include <cstdlib>
#include <ctime>

SnakeNav::SnakeNav() {
    Initialize();
}

void SnakeNav::Initialize() {
    // Инициализация координат
    body.clear();
    body.push_back({10, 10});
    
    // Генерация цели
    target.x = rand() % 20 + 1;
