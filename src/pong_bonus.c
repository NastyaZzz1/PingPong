#include <stdio.h>
#include <stdlib.h>  
#include <fcntl.h>    // Работа с файлами
#include <termios.h>  // Управление терминалом
#include <unistd.h>   // POSIX API для функции usleep()

#define WIDTH 80
#define HEIGHT 25
#define PADDLE_SIZE 3
#define WINNING_SCORE 21

char field[HEIGHT][WIDTH];
int ball_x, ball_y, ball_dx, ball_dy;
int player1_score, player2_score;
int player1_pos, player2_pos;

void init_game() {
    player1_pos = (HEIGHT / 2) - (PADDLE_SIZE / 2);
    player2_pos = (HEIGHT / 2) - (PADDLE_SIZE / 2);

    ball_x = WIDTH / 2;
    ball_y = HEIGHT / 2;

    ball_dx = 1;
    ball_dy = 1;
}

void draw_field() {
    system("clear");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (y == 0 || y == HEIGHT - 1) {
                field[y][x] = '-';

            } else if (x == 0 || x == WIDTH - 1) {
                field[y][x] = '|';

            } else if (x == 1 && y >= player1_pos && y < player1_pos + PADDLE_SIZE) {
                field[y][x] = '#';

            } else if (x == WIDTH - 2 && y >= player2_pos && y < player2_pos + PADDLE_SIZE) {
                field[y][x] = '#';

            } else if (x == ball_x && y == ball_y) {
                field[y][x] = 'O';

            } else {
                field[y][x] = ' ';
            }
        }
    }

    printf("Score: Player 1: %d | Player 2: %d\n", player1_score, player2_score);
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(field[y][x]);
        }
        putchar('\n');
    }
}

// Проверка нажатия клавиш
int kbhit(void) {
    // Структуры для управления терминалом
    struct termios oldt, newt;
    // Переменная для хранения старых флагов
    int oldf;

    // STDIN_FILENO - файловый дескриптор
    // Получение текущих атрибутов терминала
    tcgetattr(STDIN_FILENO, &oldt);
    // Копирование атрибутов
    newt = oldt;

    // Отключение канонического режима и эха
    newt.c_lflag &= ~(ICANON | ECHO);
    // Установка новых атрибутов
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    // Получение текущих флагов
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);

    // Установка неблокирующего режима
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    int ch = getchar();

    // Восстановление старых атрибутов
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);

    // Восстановление старых флагов
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if (ch != EOF) {
        ungetc(ch, stdin);  // Возврат символа в поток
        return 1;
    }
    return 0;
}

void update_ball() {
    ball_x += ball_dx;
    ball_y += ball_dy;

    // Проверка столкновения с верхней и нижней границами
    if (ball_y <= 1 || ball_y >= HEIGHT - 2) {
        ball_dy = -ball_dy;
    }

    // Проверка улета мячика за левую границу поля
    if (ball_x <= 2) {
        if (ball_y >= player1_pos && ball_y < player1_pos + PADDLE_SIZE) {
            ball_dx = -ball_dx;
        } else {
            player2_score++;
            init_game();
        }
    }

    // Проверка улета мячика за правую границу поля
    if (ball_x >= WIDTH - 3) {
        if (ball_y >= player2_pos && ball_y < player2_pos + PADDLE_SIZE) {
            ball_dx = -ball_dx;
        } else {
            player1_score++;
            init_game();
        }
    }
}

void update_paddles() {
    if (kbhit()) {
        char ch = getchar();
        if (ch == 'a' && player1_pos > 1) player1_pos--;
        if (ch == 'z' && player1_pos < HEIGHT - PADDLE_SIZE - 1) player1_pos++;
        if (ch == 'k' && player2_pos > 1) player2_pos--;
        if (ch == 'm' && player2_pos < HEIGHT - PADDLE_SIZE - 1) player2_pos++;
    }
}

int main() {
    init_game();
    while (player1_score < WINNING_SCORE && player2_score < WINNING_SCORE) {
        draw_field();
        update_ball();
        update_paddles();
        usleep(100000);
    }

    if (player1_score == WINNING_SCORE) {
        printf("Congratulate! Player 1 win!\n");
    } else {
        printf("Congratulate! Player 2 win!\n");
    }

    return 0;
}
