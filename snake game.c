#include <stdio.h>
#include <conio.h>
#include <windows.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 30
#define HEIGHT 20
#define MAX_LENGTH 100

typedef struct {
    int x;
    int y;
} Point;

Point snake[MAX_LENGTH];
Point food;
int length = 1;
int dirX, dirY;
int score = 0;
int gameOver;

void initGame(){
    snake[0].x = WIDTH / 2;
    snake[0].y = HEIGHT / 2;
    food.x = rand() % WIDTH;
    food.y = rand() % HEIGHT;
    dirX = 1;
    dirY = 0;
    gameOver = 0;
    srand(time(NULL));
}



void gotoXY(int x, int y){
    COORD coord = {x, y};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void hideCursor(){
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 1;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(consoleHandle, &info);
}

void showCursor(){
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 1;
    info.bVisible = TRUE;
    SetConsoleCursorInfo(consoleHandle, &info);
}

void draw(){
    char buffer[HEIGHT][WIDTH+1];
    for(int j = 0; j != HEIGHT; j++){
        for(int i = 0; i != WIDTH; i++){
            int buffered = 0;
            if(i == 0 || i == WIDTH - 1 || j == 0 || j == HEIGHT - 1){
                buffer[j][i] = '#';
                buffered = 1;
            }else if(i == snake[0].x && j == snake[0].y){
                 buffer[j][i] = 'O';
                 buffered = 1;
            }else if(i == food.x && j == food.y){
                buffer[j][i] = '*';
                buffered = 1;
            }else{
                for (int k = 1; k != length; k++){
                    if ( i == snake[k].x && j == snake[k].y){
                        buffer[j][i] = 'o';
                        buffered = 1;
                        break;
                    }
                }
            }

            if (!buffered)
                buffer[j][i] = ' ';
        }
        buffer[j][WIDTH] = '\0';
    }

    hideCursor();
    gotoXY(0, 0);
    for (int j = 0; j != HEIGHT; j++){
        printf("%s\n",buffer[j]);
    }
}

void input(){
    if(_kbhit()){
            int first = _getch();
            if(first == 224){
                int key = _getch();
                switch(key){
                   case 72: if(dirY != 1) {dirX = 0; dirY = -1;} break;  // Up arrow
                   case 80: if(dirY != -1) {dirX = 0; dirY = 1;} break;   // Down arrow
                   case 75: if(dirX != 1) {dirX = -1; dirY = 0;} break;  // Left arrow
                   case 77: if(dirX != -1) {dirX = 1; dirY = 0;} break;   // Right arrow
                }
            }
            else if(first == 'q' || first == 'Q')
                gameOver = 1;
    }
}

int recreatFood(){
    for (int k = 0; k != length; k++){
        if (food.x == snake[k].x && food.y == snake[k].y){
            return 1;
            break;
        }
    }
    return 0;
}

void logic(){

    Point oldTail = snake[length - 1];

    for (int i = length - 1; i != 0; i--){
        snake[i] = snake[i - 1];
    }

    snake[0].x += dirX;
    snake[0].y += dirY;

    if(snake[0].x == food.x && snake[0].y == food.y){
        if (length != MAX_LENGTH){
            length ++;
            snake[length - 1] = oldTail;
        }
        score += 10;

        do{
            food.x = rand() % (WIDTH - 2) + 1;
            food.y = rand() % (HEIGHT - 2) + 1;
        }while(recreatFood());
    }

    for (int k = 1; k != length; k++){
        if (snake[0].x == snake[k].x && snake[0].y == snake[k].y){
            gameOver =1;
            return;
        }
    }

    if(snake[0].x == 0 || snake[0].x == WIDTH - 1 || snake[0].y == 0 || snake[0].y == HEIGHT - 1){
        gameOver = 1;
        return;
    }
}

int main(){
    initGame();
    while(!gameOver){
        draw();
        input();
        logic();
        Sleep(500);
    }
    printf("\nYour score is: %d\n", score);
    showCursor();

    return 0;
}
