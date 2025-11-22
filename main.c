#include "snake.h"

int main() {
    Snake snake;
    Food food;
    int game_over = 0;
    int direction = 0;
    int input;
    int old_tail_x, old_tail_y;
    printf("\n");
    printf("\n");
    printf("\n");
    printf("\n");
    srand(time(NULL));
    hidecursor();
    init_game(&snake, &food);
    draw_map();
    draw_snake(&snake);
    draw_food(&food);
    update_score(snake.score);
    
    while (!game_over) {
        // 保存蛇尾位置用于清除
        old_tail_x = snake.body[snake.length - 1].x;
        old_tail_y = snake.body[snake.length - 1].y;
        
        //读取键盘输入，并且防止反向自杀
        if (_kbhit()) {
            input = _getch();
            if (input == 'w' && direction != 2) direction = 0;
            else if (input == 'd' && direction != 3) direction = 1;
            else if (input == 's' && direction != 0) direction = 2;
            else if (input == 'a' && direction != 1) direction = 3;
        }
        
        snake.direction = direction;
        move_snake(&snake, direction);
        
        // 检查是否吃到食物
        if (snake.body[0].x == food.position.x && snake.body[0].y == food.position.y) {
            // 增加蛇的长度，将新的蛇尾位置设为旧的蛇尾位置
            snake.body[snake.length].x = old_tail_x;
            snake.body[snake.length].y = old_tail_y;
            snake.length++;
            snake.score++;
            generate_food(&food, &snake);
        } else {
            // 如果没有吃到食物，清除蛇尾
            clear_position(old_tail_x, old_tail_y);
        }
        
        // 重新绘制蛇头和食物
        gotoxy(snake.body[0].x + 1, snake.body[0].y + 1);
        printf("O");
        draw_food(&food);
        update_score(snake.score);
        
        game_over = check_collision(&snake);
        Sleep(200);     //移速200
    }
    
    gotoxy(WIDTH/2 - 5, HEIGHT/2);
    printf("游戏结束！");
    gotoxy(WIDTH/2 - 5, HEIGHT/2 + 1);
    printf("最终得分: %d", snake.score);
    _getch();   //等待按任意键退出
    
    return 0;
}