#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH  60
#define HEIGHT 20
#define SNOW_COUNT 80

typedef struct {
    int x, y;
    char ch;
} Snowflake;

int main(void)
{
    Snowflake snow[SNOW_COUNT];

    srand((unsigned int)time(NULL));

    // 初始化雪花
    for (int i = 0; i < SNOW_COUNT; i++) {
        snow[i].x = rand() % WIDTH;
        snow[i].y = rand() % HEIGHT;
        const char *chars = "*+.";
        snow[i].ch = chars[rand() % 3];
    }

    // 隐藏光标，清屏
    printf("\033[?25l");

    while (1) {
        printf("\033[H"); // 光标回左上角

        // 画每一行
        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                char out = ' ';
                for (int i = 0; i < SNOW_COUNT; i++) {
                    if (snow[i].x == x && snow[i].y == y) {
                        out = snow[i].ch;
                        break;
                    }
                }
                if (out == ' ') {
                    putchar(' ');
                } else {
                    // 白色/青色雪花
                    printf("\033[37m%c\033[0m", out);
                }
            }
            putchar('\n');
        }

        // 雪花下落
        for (int i = 0; i < SNOW_COUNT; i++) {
            snow[i].y++;
            // 偶尔左右飘一下
            if (rand() % 5 == 0) {
                snow[i].x += (rand() % 3) - 1;
                if (snow[i].x < 0) snow[i].x = 0;
                if (snow[i].x >= WIDTH) snow[i].x = WIDTH - 1;
            }
            // 落地后回到顶部重新生成
            if (snow[i].y >= HEIGHT) {
                snow[i].y = 0;
                snow[i].x = rand() % WIDTH;
            }
        }

        usleep(80000); // 80ms 一帧
    }

    printf("\033[?25h"); // 正常不会执行到这里
    return 0;
}
