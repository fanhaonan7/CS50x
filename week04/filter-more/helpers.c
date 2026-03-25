#include "helpers.h"
#include <math.h>

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            BYTE tmp = (BYTE) round(
                (image[i][j].rgbtBlue + image[i][j].rgbtGreen + image[i][j].rgbtRed) / 3.0);
            image[i][j].rgbtBlue = tmp;
            image[i][j].rgbtGreen = tmp;
            image[i][j].rgbtRed = tmp;
        }
    }
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width / 2.0; j++)
        {
            RGBTRIPLE tmp = image[i][j];
            image[i][j] = image[i][width - 1 - j];
            image[i][width - 1 - j] = tmp;
        }
    }
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE copy[height][width];
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
            copy[i][j] = image[i][j];
    }
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            int n = 0;
            int blue = 0, green = 0, red = 0;
            for (int row = -1; row < 2; row++)
            {
                for (int col = -1; col < 2; col++)
                {
                    int new_row = i + row, new_col = j + col;
                    if (new_row < height && new_row >= 0 && new_col < width && new_col >= 0)
                    {
                        n++;
                        blue += copy[new_row][new_col].rgbtBlue;
                        green += copy[new_row][new_col].rgbtGreen;
                        red += copy[new_row][new_col].rgbtRed;
                    }
                }
            }
            image[i][j].rgbtBlue = (BYTE) round((double) blue / n);
            image[i][j].rgbtGreen = (BYTE) round((double) green / n);
            image[i][j].rgbtRed = (BYTE) round((double) red / n);
        }
    }
}

// Detect edges
void edges(int height, int width, RGBTRIPLE image[height][width])
{
    // sobel kernels
    int Gx[3][3] = {{-1, 0, 1}, {-2, 0, 2}, {-1, 0, 1}};
    int Gy[3][3] = {{-1, -2, -1}, {0, 0, 0}, {1, 2, 1}};

    // copy
    RGBTRIPLE copy[height][width];
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
            copy[i][j] = image[i][j];
    }

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            int xblue = 0, xgreen = 0, xred = 0;
            int yblue = 0, ygreen = 0, yred = 0;
            for (int row = -1; row < 2; row++)
            {
                for (int col = -1; col < 2; col++)
                {
                    int new_row = i + row, new_col = j + col;
                    if (new_row < height && new_row >= 0 && new_col < width && new_col >= 0)
                    {
                        int krow = row + 1;
                        int kcol = col + 1;

                        xblue += copy[new_row][new_col].rgbtBlue * Gx[krow][kcol];
                        xgreen += copy[new_row][new_col].rgbtGreen * Gx[krow][kcol];
                        xred += copy[new_row][new_col].rgbtRed * Gx[krow][kcol];

                        yblue += copy[new_row][new_col].rgbtBlue * Gy[krow][kcol];
                        ygreen += copy[new_row][new_col].rgbtGreen * Gy[krow][kcol];
                        yred += copy[new_row][new_col].rgbtRed * Gy[krow][kcol];
                    }
                }
            }
            int blue = round(sqrt(xblue * xblue + yblue * yblue));
            int green = round(sqrt(xgreen * xgreen + ygreen * ygreen));
            int red = round(sqrt(xred * xred + yred * yred));

            image[i][j].rgbtRed = red > 255 ? 255 : red;
            image[i][j].rgbtGreen = green > 255 ? 255 : green;
            image[i][j].rgbtBlue = blue > 255 ? 255 : blue;
        }
    }
}
