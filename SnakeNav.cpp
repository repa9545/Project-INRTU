#include "SnakeNav.h"
#include <iostream>
#include <fstream>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <windows.h>
#include <conio.h>

SnakeNav::SnakeNav() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    dir = Direction::RIGHT;
    mode = ControlMode::AUTO;
    score = 0;
    speedDelay = 120;
    gameOver = false;
    paused = false;

    int startX = width / 2;
    int startY = height / 2;
    body.push_back({ startX, startY });
    body.push_back({ startX - 1, startY });
    body.push_back({ startX - 2, startY });

    SpawnTarget();
}

void SnakeNav::SetCursor(int x, int y) {
    COORD coord;
    coord.X = static_cast<SHORT>(x);
    coord.Y = static_cast<SHORT>(y);
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void SnakeNav::HideCursor() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hOut, &cursorInfo);
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(hOut, &cursorInfo);
}

bool SnakeNav::IsCellOccupied(int x, int y) const {
    for (const auto& seg : body) {
        if (seg.x == x && seg.y == y) return true;
    }
    return false;
}

void SnakeNav::SpawnTarget() {
    do {
        target.x = 1 + std::rand() % (width - 2);
        target.y = 1 + std::rand() % (height - 2);
    } while (IsCellOccupied(target.x, target.y));
}

bool SnakeNav::IsSafeMove(Point nextPos) const {
    if (nextPos.x <= 0 || nextPos.x >= width - 1 || nextPos.y <= 0 || nextPos.y >= height - 1) {
        return false;
    }
    for (size_t i = 0; i + 1 < body.size(); ++i) {
        if (body[i] == nextPos) return false;
    }
    return true;
}

Direction SnakeNav::ComputeAutoDirection() {
    struct Candidate {
        Direction d;
        Point next;
        int dist;
    };

    Point head = body.front();
    std::vector<Candidate> candidates = {
        { Direction::UP,    { head.x, head.y - 1 }, 0 },
        { Direction::DOWN,  { head.x, head.y + 1 }, 0 },
        { Direction::LEFT,  { head.x - 1, head.y }, 0 },
        { Direction::RIGHT, { head.x + 1, head.y }, 0 }
    };

    Direction bestDir = dir;
    int minDist = 1000000;
    bool found = false;

    for (auto& c : candidates) {
        if ((dir == Direction::UP && c.d == Direction::DOWN) ||
            (dir == Direction::DOWN && c.d == Direction::UP) ||
            (dir == Direction::LEFT && c.d == Direction::RIGHT) ||
            (dir == Direction::RIGHT && c.d == Direction::LEFT)) {
            continue;
        }
        if (IsSafeMove(c.next)) {
            c.dist = std::abs(c.next.x - target.x) + std::abs(c.next.y - target.y);
            if (c.dist < minDist) {
                minDist = c.dist;
                bestDir = c.d;
                found = true;
            }
        }
    }
    return found ? bestDir : dir;
}

void SnakeNav::HandleInput() {
    while (_kbhit()) {
        int ch = _getch();
        if (ch == 0 || ch == 224) {
            int arrow = _getch();
            if (mode == ControlMode::MANUAL) {
                if (arrow == 72 && dir != Direction::DOWN) dir = Direction::UP;
                else if (arrow == 80 && dir != Direction::UP) dir = Direction::DOWN;
                else if (arrow == 75 && dir != Direction::RIGHT) dir = Direction::LEFT;
                else if (arrow == 77 && dir != Direction::LEFT) dir = Direction::RIGHT;
            }
            continue;
        }

        // Переключение режима M / Ь
        if (ch == 'm' || ch == 'M' || ch == 236 || ch == 172 || ch == 156) {
            mode = (mode == ControlMode::AUTO) ? ControlMode::MANUAL : ControlMode::AUTO;
        }
        // Пауза P / З
        else if (ch == 'p' || ch == 'P' || ch == 167 || ch == 135) {
            paused = !paused;
        }
        // Выход X / Ч
        else if (ch == 'x' || ch == 'X' || ch == 231 || ch == 151 || ch == 27) {
            gameOver = true;
        }
        else if (mode == ControlMode::MANUAL) {
            if ((ch == 'w' || ch == 'W' || ch == 230 || ch == 150) && dir != Direction::DOWN) dir = Direction::UP;
            else if ((ch == 's' || ch == 'S' || ch == 235 || ch == 155) && dir != Direction::UP) dir = Direction::DOWN;
            else if ((ch == 'a' || ch == 'A' || ch == 228 || ch == 148) && dir != Direction::RIGHT) dir = Direction::LEFT;
            else if ((ch == 'd' || ch == 'D' || ch == 162 || ch == 130) && dir != Direction::LEFT) dir = Direction::RIGHT;
        }
    }
}

void SnakeNav::Update() {
    if (paused || gameOver) return;

    if (mode == ControlMode::AUTO) {
        dir = ComputeAutoDirection();
    }

    Point nextHead = body.front();
    switch (dir) {
    case Direction::UP:    nextHead.y--; break;
    case Direction::DOWN:  nextHead.y++; break;
    case Direction::LEFT:  nextHead.x--; break;
    case Direction::RIGHT: nextHead.x++; break;
    }

    if (nextHead.x <= 0 || nextHead.x >= width - 1 || nextHead.y <= 0 || nextHead.y >= height - 1) {
        gameOver = true;
        return;
    }

    for (size_t i = 0; i < body.size(); ++i) {
        if (body[i] == nextHead) {
            gameOver = true;
            return;
        }
    }

    body.insert(body.begin(), nextHead);

    if (nextHead == target) {
        score += 10;
        if (speedDelay > 45) speedDelay -= 5;
        SpawnTarget();
    }
    else {
        SetCursor(body.back().x, body.back().y);
        std::cout << ' ';
        body.pop_back();
    }
}

void SnakeNav::DrawBorders() {
    for (int x = 0; x < width; ++x) {
        SetCursor(x, 0);
        std::cout << '#';
        SetCursor(x, height - 1);
        std::cout << '#';
    }
    for (int y = 0; y < height; ++y) {
        SetCursor(0, y);
        std::cout << '#';
        SetCursor(width - 1, y);
        std::cout << '#';
    }
}

void SnakeNav::DrawTelemetry() {
    int panelX = width + 4;
    SetCursor(panelX, 1);
    std::cout << "=== АСУ SNAKE-NAV ===";
    SetCursor(panelX, 3);
    std::cout << "Режим:   " << (mode == ControlMode::AUTO ? "АВТО (АСУ)  " : "РУЧНОЙ      ");
    SetCursor(panelX, 4);
    std::cout << "Счет:    " << score << "      ";
    SetCursor(panelX, 5);
    std::cout << "Длина:   " << body.size() << "      ";
    SetCursor(panelX, 6);
    std::cout << "Цикл:    " << speedDelay << " мс   ";
    SetCursor(panelX, 7);
    std::cout << "Статус:  " << (paused ? "ПАУЗА   " : "АКТИВЕН ");

    SetCursor(panelX, 9);
    std::cout << "Управление:";
    SetCursor(panelX, 10);
    std::cout << "[M] - Смена режима";
    SetCursor(panelX, 11);
    std::cout << "[W/A/S/D] - Курс";
    SetCursor(panelX, 12);
    std::cout << "[P] - Пауза";
    SetCursor(panelX, 13);
    std::cout << "[X] - Выход";
}

void SnakeNav::Render() {
    SetCursor(target.x, target.y);
    std::cout << '*';

    for (size_t i = 0; i < body.size(); ++i) {
        SetCursor(body[i].x, body[i].y);
        std::cout << (i == 0 ? '@' : 'o');
    }
    DrawTelemetry();
}

void SnakeNav::SaveRecord() {
    std::ofstream out("records.txt", std::ios::app);
    if (out.is_open()) {
        out << (mode == ControlMode::AUTO ? "AUTO" : "MANUAL") << " "
            << score << " " << body.size() << "\n";
    }
}

void SnakeNav::ShowRecordsScreen() {
    SaveRecord();
    std::vector<RecordEntry> records;
    std::ifstream in("records.txt");
    RecordEntry entry;
    while (in >> entry.mode >> entry.score >> entry.length) {
        records.push_back(entry);
    }
    std::sort(records.begin(), records.end(), [](const RecordEntry& a, const RecordEntry& b) {
        return a.score > b.score;
        });

    system("cls");
    std::cout << "=== СИМУЛЯЦИЯ ЗАВЕРШЕНА ===\n";
    std::cout << "Итоговый счет: " << score << " | Длина объекта: " << body.size() << "\n\n";
    std::cout << "ТОП-5 РЕЗУЛЬТАТОВ (records.txt):\n";
    for (size_t i = 0; i < records.size() && i < 5; ++i) {
        std::cout << i + 1 << ". Режим: " << records[i].mode
            << " | Счет: " << records[i].score
            << " | Длина: " << records[i].length << "\n";
    }
    std::cout << "\nНажмите любую клавишу для выхода...";
    _getch();
}

void SnakeNav::Run() {
    system("cls");
    HideCursor();
    DrawBorders();
    while (!gameOver) {
        HandleInput();
        Update();
        Render();
        Sleep(speedDelay);
    }
    ShowRecordsScreen();
}
