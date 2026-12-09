#include <math.h>

#include "helpers.h"

static BYTE clamp_byte(int value)
{
    return value > 255 ? 255 : (BYTE) value;
}

void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            BYTE avg = (BYTE) round(
                (image[i][j].rgbtRed + image[i][j].rgbtGreen + image[i][j].rgbtBlue) / 3.0);
            image[i][j].rgbtRed = avg;
            image[i][j].rgbtGreen = avg;
            image[i][j].rgbtBlue = avg;
        }
    }
}

void sepia(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            BYTE r = image[i][j].rgbtRed;
            BYTE g = image[i][j].rgbtGreen;
            BYTE b = image[i][j].rgbtBlue;

            image[i][j].rgbtRed = clamp_byte((int) round(0.393 * r + 0.769 * g + 0.189 * b));
            image[i][j].rgbtGreen = clamp_byte((int) round(0.349 * r + 0.686 * g + 0.168 * b));
            image[i][j].rgbtBlue = clamp_byte((int) round(0.272 * r + 0.534 * g + 0.131 * b));
        }
    }
}

void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width / 2; j++)
        {
            RGBTRIPLE tmp = image[i][j];
            image[i][j] = image[i][width - 1 - j];
            image[i][width - 1 - j] = tmp;
        }
    }
}

void blur(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE copy[height][width];
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            copy[i][j] = image[i][j];
        }
    }

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            int sum_red = 0;
            int sum_green = 0;
            int sum_blue = 0;
            int count = 0;

            for (int di = -1; di <= 1; di++)
            {
                int r = i + di;
                if (r < 0 || r >= height)
                {
                    continue;
                }
                for (int dj = -1; dj <= 1; dj++)
                {
                    int c = j + dj;
                    if (c < 0 || c >= width)
                    {
                        continue;
                    }
                    sum_red += copy[r][c].rgbtRed;
                    sum_green += copy[r][c].rgbtGreen;
                    sum_blue += copy[r][c].rgbtBlue;
                    count++;
                }
            }

            image[i][j].rgbtRed = (BYTE) round((double) sum_red / count);
            image[i][j].rgbtGreen = (BYTE) round((double) sum_green / count);
            image[i][j].rgbtBlue = (BYTE) round((double) sum_blue / count);
        }
    }
}
