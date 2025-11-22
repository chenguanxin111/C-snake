#ifndef SNAKE_H
#define SNAKE_H

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>

#define _kbhit kbhit
#define _getch getch
#define WIDTH 60
#define HEIGHT 30
#define SNAKE_MAX_LENGTH 900

//蛇身坐标和食物坐标结构体
typedef struct {
    int x, y;   //x,y坐标
} Point;

//蛇的结构体
typedef struct {
    Point body[SNAKE_MAX_LENGTH];   //蛇身长度数组，最长900个单位
    int length;     
    int direction;
    int score;
} Snake;

//食物结构体
typedef struct {
    Point position;
    int exist;      //判断是否有食物存在
} Food;

void gotoxy(int x, int y);
void hidecursor();
void init_game(Snake *snake, Food *food);
void draw_map();
void draw_snake(Snake *snake);
void draw_food(Food *food);
void update_score(int score);
void clear_position(int x, int y);
int check_collision(Snake *snake);
void move_snake(Snake *snake, int direction);
void generate_food(Food *food, Snake *snake);

#endif