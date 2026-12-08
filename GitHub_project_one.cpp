// GitHub_project_one.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <conio.h>
#include <windows.h>
#include <ctime>
#include <vector>




using namespace std;

const int width = 32;
const int height = 16;

struct Point {
    int x;
    int y;

};

bool gameOver;
Point head;

void SetupConsole() {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hConsole, &cursorInfo);
    cursorInfo.bVisible = false;
    SetConsoleCursorInfo(hConsole, &cursorInfo);
}

void ResetCursor() {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD cursorPosition = { 0, 0 };
    SetConsoleCursorPosition(hConsole, cursorPosition);

}

void Setup() {
    SetupConsole();
    gameOver = false;
    

    
}

void Draw() {
    ResetCursor();
    
}

void Input() {

}

void Logic() {

}


int main()
{
    setlocale(LC_ALL, "Russian");

    Setup();
    while (!gameOver) {
        Draw();
        Input();
        Logic();
        Sleep(100);

    }
    return 0;
}


