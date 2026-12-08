# SnakeNav.h
#ifndef SNAKE_NAV_H
#define SNAKE_NAV_H

#include <vector>
#include <windows.h>

struct SnakeSegment {
    int x, y;
};

struct Target {
    int x, y;
};

class SnakeNav {
public:
    SnakeNav();
    void Run();
    void Initialize();
    void Update();
    void Draw();
    void AutoPilot();
    void ManualControl();
    void SaveRecord();

private:
    std::vector<SnakeSegment> body;
    Target target;
    bool isPaused;
    bool isAutoMode;
    int score;
    int speed;
    std::vector<COORD> walls;
};

#endif // SNAKE_NAV_H