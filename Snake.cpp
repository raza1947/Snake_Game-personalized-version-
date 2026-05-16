#include <iostream>
#include <deque>
#include <iomanip>
#include <windows.h>
#include <conio.h>
#include <random>

using namespace std;

// function declarations
void Direction(char c);
bool Move();
void initialSnake();
void displaySnake();
void GameOver();

struct SnakePart
{
    int x, y;
};
deque<SnakePart> snake;

// univeral variables
string Name;
int Mode;
int HeadX = 10;
int HeadY = 6;

int headposition;
int boundry_width = 80;
int boundry_height = 24;

int foodx = 5;
int foody = 5;
int score = 0;

// Random generator
int RandomX()
{
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> distx(2, 58);
    return distx(gen);
}
int RandomY()
{
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> disty(2, 23);
    return disty(gen);
}
// enum Directions
enum direction
{
    Up,
    Down,
    Left,
    Right
};
direction current = Right;

// universal function
// gotoxy function
void gotoxy(int x, int y);

void food(int x, int y)
{
    gotoxy(x, y);
    cout
        << "#";
}

// initial snake
void initialSnake()
{
    SnakePart snkPrt;
    snkPrt.x = HeadX;
    snkPrt.y = HeadY;
    snake.push_back(snkPrt);

    gotoxy(snake.back().x, snake.back().y);
    cout << "0";
}

void drawFood()
{
    gotoxy(foodx, foody);
    cout << "#";
}

void FoodCollision()
{
    if (foodx == HeadX && foody == HeadY)
    {
        SnakePart tail = snake[0];
        snake.push_back(tail);
        score += 5;
        foodx = RandomX();
        foody = RandomY();
        gotoxy(foodx, foody);
        cout << "#";
    }
    gotoxy(0, boundry_height);
    cout << Name << "'s Score: " << score;
}
// Body of the snake;

void drawSnake()
{
    for (int i = 0; i < boundry_height; i++)
    {
        if (i == 0 || i == boundry_height - 1)
        {
            for (int j = 0; j < boundry_width; j++)
            {
                cout << "-";
            }
            cout << endl;
        }
        else
        {
            cout << "|" << setw(boundry_width - 1) << "|";
            cout << endl;
        }
    }
    initialSnake();
    drawFood();
    gotoxy(0, boundry_height);
    cout << Name << "'s Score: " << score;
}

void displaySnake()
{
    gotoxy(HeadX, HeadY);
    cout << "0";
    for (int i = 1; i < snake.size(); i++)
    {
        gotoxy(snake[i].x, snake[i].y);
        cout << "o";
    }
}

void Direction(char c)
{
    if (c == -32 || c == 224)
    {
        c = _getch();
        if (c == 72 && current != Down)
            current = Up;
        if (c == 80 && current != Up)
            current = Down;
        if (c == 75 && current != Right)
            current = Left;
        if (c == 77 && current != Left)
            current = Right;
    }
}

bool Move()
{
    if (_kbhit())
    {
        char c = _getch();
        Direction(c);
    }
    SnakePart tail = snake.back();
    for (int i = snake.size() - 1; i > 0; i--)
    {
        snake[i] = snake[i - 1];
    }

    switch (current)
    {
    case Up:
        HeadY--;
        if (Mode == 1)
            Sleep(200);
        else if (Mode == 3)
            Sleep(100);
        else
            Sleep(150);
        break;
    case Down:
        if (Mode == 1)
            Sleep(200);
        else if (Mode == 3)
            Sleep(100);
        else
            Sleep(150);
        HeadY++;
        break;
    case Left:
        if (Mode == 1)
            Sleep(100);
        else if (Mode == 3)
            Sleep(50);
        else
            Sleep(75);
        HeadX--;
        break;
    case Right:
        if (Mode == 1)
            Sleep(100);
        else if (Mode == 3)
            Sleep(50);
        else
            Sleep(75);
        HeadX++;
        break;
    }
    snake[0].x = HeadX;
    snake[0].y = HeadY;

    gotoxy(tail.x, tail.y);
    cout << " ";
    displaySnake();
    for (int i = 1; i < snake.size(); i++)
    {
        if (snake[i].x == HeadX && snake[i].y == HeadY)
            return false;
    }
    if (HeadX >= boundry_width - 1 || HeadX <= 0 || HeadY <= 0 || HeadY >= boundry_height - 1)
        return false;
    FoodCollision();
    return true;
}
// goto Funciton;
void gotoxy(int x, int y)
{
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}
int main()
{
    cout << "Enter your Name: ";
    cin >> Name;
    cout << endl
         << endl;
    cout << "SET DIFFICULTY" << endl;
    cout << "1: Easy" << endl;
    cout << "2: Medium" << endl;
    cout << "3: Hard" << endl;
    cout << "NOTE: if not chosen or pressed any other key, the difficulty will be\n"
         << "automatically set to medium Choose difficulty level: ";
    cin >> Mode;

    system("cls");

    HANDLE hOut;
    CONSOLE_CURSOR_INFO conCursorInfo;
    hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    conCursorInfo.dwSize = 100;
    conCursorInfo.bVisible = false;
    SetConsoleCursorInfo(hOut, &conCursorInfo);
    drawSnake();

    while (true)
    {
        if (!Move())
            break;
    }
    gotoxy(25, 10);
    cout << "--------------" << endl;
    gotoxy(25, 11);
    cout << " Game Over!" << endl;
    gotoxy(25, 12);
    cout << " Score: " << score << endl;
    gotoxy(25, 13);
    cout << "--------------";
    gotoxy(0, boundry_height + 1);
    return 0;
}