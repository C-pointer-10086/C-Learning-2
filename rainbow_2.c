#include <stdio.h>

int main(void)
{
    const char *song[] = {"阳", "光", "彩", "虹", "小", "白", "马"};
    const char *colors[] = {
        "\033[31m",            // 红
        "\033[38;2;255;165;0m", // 橙
        "\033[33m",            // 黄
        "\033[32m",            // 绿
        "\033[36m",            // 青
        "\033[34m",            // 蓝
        "\033[35m"             // 紫
    };

    while (1) {
        for (int start = 0; start < 7; start++) {
            for (int i = 0; i < 7; i++) {
                printf("%s%s\033[0m", colors[(start + i) % 7], song[i]);
            }
            printf("\n");
        }
    }

    return 0;
}
