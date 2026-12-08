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
