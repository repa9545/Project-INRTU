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
