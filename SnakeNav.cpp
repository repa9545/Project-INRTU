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
    target.y = rand() % 20 + 1;
    
    // Генерация стен
    walls.clear();
    for (int i = 0; i < 20; ++i) {
        walls.push_back({i, 0});
        walls.push_back({i, 20});
        walls.push_back({0, i});
        walls.push_back({20, i});
    }
    
    isPaused = false;
    isAutoMode = true;
    score = 0;
    speed = 100;
}

void SnakeNav::Run() {
    while (true) {
        if (_kbhit()) {
            char key = _getch();
            if (key == 'M' || key == 'ь') {
                isAutoMode = !isAutoMode;
            }
            else if (key == 'P' || key == 'з') {
                isPaused = !isPaused;
            }
            else if (key == 'X' || key == 'ч') {
                break;
            }
        }

        if (!isPaused) {
            Update();
            Draw();
        }
    }
}

void SnakeNav::Update() {
    if (isAutoMode) {
        AutoPilot();
    } else {
        ManualControl();
    }

    // Проверка столкновений
    if (CheckCollision()) {
        SaveRecord();
        exit(0);
    }
}

void SnakeNav::Draw() {
    // Очистка экрана
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD home = {0, 0};
    SetConsoleCursorPosition(hConsole, home);

    // Отрисовка стен
    for (const auto& wall : walls) {
        SetConsoleCursorPosition(hConsole, wall);
        std::cout << "#";
    }

    // Отрисовка змейки
    for (const auto& segment : body) {
        SetConsoleCursorPosition(hConsole, {segment.x, segment.y});
        std::cout << "*";
    }

    // Отрисовка цели
    SetConsoleCursorPosition(hConsole, {target.x, target.y});
    std::cout << "T";

    // Панель телеметрии
    SetConsoleCursorPosition(hConsole, {0, 22});
    std::cout << "Режим: " << (isAutoMode ? "АВТО" : "РУЧНОЙ");
    std::cout << " | Счет: " << score << " | Длина: " << body.size();
    std::cout << " | Скорость: " << speed << "ms";
}

void SnakeNav::AutoPilot() {
    // Логика автопилота
    // Простой алгоритм: двигаться к цели, избегая стен и тела
    // Реализация алгоритма автопилота
}

void SnakeNav::ManualControl() {
    // Обработка ввода
    // Реализация управления змейкой
}

void SnakeNav::SaveRecord() {
    // Сохранение рекорда в файл
    // Реализация сохранения в records.txt
}

bool SnakeNav::CheckCollision() {
    // Проверка столкновения с стеной или телом
    // Реализация проверки коллизий
    return false;
}
