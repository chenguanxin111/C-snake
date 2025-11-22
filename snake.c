#include "snake.h"

//控制光标位置
void gotoxy(int x, int y) {
    COORD coord = {x, y};                                                  //windows.h自带结构体COORD，存储坐标信息
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);      //设置光标位置，GetStdHandle(STD_OUTPUT_HANDLE)得到输出句柄，即屏幕
}

//隐藏光标，提高游戏质感
void hidecursor() {                                                        
    CONSOLE_CURSOR_INFO cursorInfo;     //windows.h自带光标信息结构体                                           
    cursorInfo.dwSize = 100;    //设置光标100%，为完整的竖杠，25%即为下划线
    cursorInfo.bVisible = FALSE;    //设置光标为不可见
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);     //充值光标信息
}

//初始化游戏，生成蛇和食物
void init_game(Snake *snake, Food *food) {      
    snake->length = 3;      //蛇出生时长度为3
    snake->direction = 0;   //蛇的方向朝上
    snake->score = 0;   //得分归零
    
    for (int i = 0; i < snake->length; i++) {   //把蛇头画在屏幕正中间，蛇身依次向下
        snake->body[i].x = WIDTH / 2;
        snake->body[i].y = HEIGHT / 2 + i;
    }
    
    generate_food(food, snake);     //随机生成食物坐标
}

//地图绘制
void draw_map() {     
    system("cls");      //system("clear screen"),首次初始化时清屏
    SetConsoleOutputCP(65001);      // 设置控制台代码页为UTF-8，便于中文显示
    
    for (int i = 0; i <= HEIGHT + 1; i++) {
        for (int j = 0; j <= WIDTH + 1; j++) {
            if (i == 0 || i == HEIGHT + 1 || j == 0 || j == WIDTH + 1) {        //快速打印#作为围栏
                printf("#");
            } else {
                printf(" ");        //‘ ’就是空地
            }
        }
        printf("\n");       //逐行打印
    }
}

//绘制蛇
void draw_snake(Snake *snake) {
    for (int i = 0; i < snake->length; i++) {
        gotoxy(snake->body[i].x + 1, snake->body[i].y + 1);     //这里把xy坐标+1，是因为绘制围栏时把第0列和第0行都给占了，+1就可以使得绘制蛇不撞墙
        printf("O");    //'O'作为蛇身
    }
}

//绘制食物
void draw_food(Food *food) {
    if (food->exist) {      //如果成功生成随机的食物坐标，就绘制食物，否则不绘制
        gotoxy(food->position.x + 1, food->position.y + 1);     //同理坐标+1
        printf("$");    //'$'作为食物
    }
}

//得分+1
void update_score(int score) {
    gotoxy(WIDTH + 5, 1);       //地图右上角绘制得分信息
    printf("得分: %d   ", score);    // 添加空格清除旧值
}

//擦除蛇尾
void clear_position(int x, int y) {
    gotoxy(x + 1, y + 1);       //这里传入的是蛇尾坐标
    printf(" ");    //打印空格清除旧值
}

//碰撞检测，1表示撞了，0表示没撞
int check_collision(Snake *snake) {
    // 检查撞墙
    if (snake->body[0].x < 0 || snake->body[0].x >= WIDTH || snake->body[0].y < 0 || snake->body[0].y >= HEIGHT) {
        return 1;
    }
    // 检查撞自己
    for (int i = 1; i < snake->length; i++) {
        if (snake->body[0].x == snake->body[i].x && snake->body[0].y == snake->body[i].y) {
            return 1;
        }
    }
    return 0;
}

//蛇的移动
void move_snake(Snake *snake, int direction) {
    // 保存蛇头位置
    int prev_x = snake->body[0].x;
    int prev_y = snake->body[0].y;
    int temp_x, temp_y;
    // 根据方向移动蛇头
    switch (direction) {
        case 0: snake->body[0].y--; break; // 上
        case 1: snake->body[0].x++; break; // 右
        case 2: snake->body[0].y++; break; // 下
        case 3: snake->body[0].x--; break; // 左
    }
    // 移动蛇身
    for (int i = 1; i < snake->length; i++) {
        temp_x = snake->body[i].x;
        temp_y = snake->body[i].y;
        snake->body[i].x = prev_x;
        snake->body[i].y = prev_y;
        prev_x = temp_x;
        prev_y = temp_y;
    }
}

//随机生成食物坐标
void generate_food(Food *food, Snake *snake) {
    int valid = 0;
    while (!valid) {
        //先随机生成坐标
        food->position.x = rand() % WIDTH;
        food->position.y = rand() % HEIGHT;
        valid = 1;

        //判断食物坐标是不是在蛇的身体上
        for (int i = 0; i < snake->length; i++) {
            if (food->position.x == snake->body[i].x && 
                food->position.y == snake->body[i].y) {
                valid = 0;
                break;
            }
        }
    }
    food->exist = 1;    //食物生成成功
}