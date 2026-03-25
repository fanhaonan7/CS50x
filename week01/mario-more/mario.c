#include <cs50.h>
#include <stdio.h>

void left(int row, int height);
void right(int row, int height);

int main(void)
{
    // 打印三角形
    int height;
    do
    {
        height = get_int("Height: ");
    }
    while (height < 1 || height > 8);
    for (int row = 1; row <= height; row++)
    {
        left(row, height);
        printf("  ");
        right(row, height);
        printf("\n");
    }
}

void left(int row, int height)
{
    // 打印' '
    for (int i = 0; i < height - row; i++)
    {
        printf(" ");
    }
    // 打印'#'
    for (int i = 0; i < row; i++)
    {
        printf("#");
    }
}

void right(int row, int height)
{
    // 打印'#'
    for (int i = 0; i < row; i++)
    {
        printf("#");
    }
}
