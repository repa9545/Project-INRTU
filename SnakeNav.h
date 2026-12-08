#pragma once
#include <vector>
#include <string>

enum class Direction { UP, DOWN, LEFT, RIGHT };
enum class ControlMode { AUTO, MANUAL };

struct Point {
    int x;
    int y;
    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }
};

struct RecordEntry {
    std::string mode;
    int score;
    int length;
};

class SnakeNav {
private:
    const int width = 36;
    const int height = 18;

    std::vector<Point> body;
    Point target;
    Direction dir;
    ControlMode mode;

    int score;
    int speedDelay;
    bool gameOver;
    bool paused;

    void SetCursor(int x, int y);
    void HideCursor();
    void DrawBorders();
    void DrawTelemetry();
    void SpawnTarget();
    bool IsCellOccupied(int x, int y) const;
    bool IsSafeMove(Point nextPos) const;
    Direction ComputeAutoDirection();
    void HandleInput();
    void Update();
    void Render();
    void SaveRecord();
    void ShowRecordsScreen();

public:
    SnakeNav();
    void Run();
};
