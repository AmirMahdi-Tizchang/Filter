#include "helpers.h"
#include <math.h>

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            // Walking through in every pixels and calcute the average of RGB.
            int average = round((image[i][j].rgbtBlue + image[i][j].rgbtRed + image[i][j].rgbtGreen) / 3.0);
            // Update new level of RGB for each pixels.
            image[i][j].rgbtBlue = average;
            image[i][j].rgbtRed = average;
            image[i][j].rgbtGreen = average;
        }
    }
    return;
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width / 2; j++)
        {
            // Replacing each pixles to the correlation of the pixels.
            RGBTRIPLE temp = image[i][j];
            image[i][j] = image[i][width - (1 + j)];
            image[i][width - (1 + j)] = temp;
        }
    }
    return;
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE copy[height][width];
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            // Copy of image file.
            copy[i][j] = image[i][j];
        }
    }
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            {
                float count = 0.0;
                int avgGreen, avgBlue, avgRed;
                avgGreen = avgBlue = avgRed = 0;
                for (int a = - 1; a < 2; a++)
                {
                    for (int b = -1; b < 2; b++)
                    {
                        // Check the nine pixels around the main pixel. Are there?
                        if (i + a < 0 || i + a > height - 1 || j + b < 0 || j + b > width - 1)
                        {
                            // if there are -> continue.
                            continue;
                        }
                        // Copy the value of RGB.
                        avgGreen += image[i + a][j + b].rgbtGreen;
                        avgBlue += image[i + a][j + b].rgbtBlue;
                        avgRed += image[i + a][j + b].rgbtRed;
                        // Make count nmber of pixels and save in count variable.
                        // Count variable should be a float to get real number (truncation).
                        count++;
                    }
                    // Round the real number because RGB can save just integer number.
                    copy[i][j].rgbtRed = round(avgRed / count);
                    copy[i][j].rgbtBlue = round(avgBlue / count);
                    copy[i][j].rgbtGreen = round(avgGreen / count);
                }
            }
        }
    }
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            // Updata the value in the "image.bmp" file.
            image[i][j].rgbtRed = copy[i][j].rgbtRed;
            image[i][j].rgbtGreen = copy[i][j].rgbtGreen;
            image[i][j].rgbtBlue = copy[i][j].rgbtBlue;
        }
    }
    return;
}

// Power -> math
int power(float a, float b)
// Return rounded sqrt of sum of squared a and b.
{
    float x = round(sqrt((a * a + b * b)));

    if (x > 255)
    {
        return 255;
    }

    return x;
}

// Detect edges
void edges(int height, int width, RGBTRIPLE image[height][width])
{
    // Have a copy from main file.
    RGBTRIPLE copy[height][width];
    int GX[3][3] = {{-1, 0, 1}, {-2, 0, 2}, {-1, 0, 1}};
    int GY[3][3] = {{-1, -2, -1}, {0, 0, 0}, {1, 2, 1}};
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            // Copy the value of RGB.
            copy[i][j] = image[i][j];
        }
    }
    // Walking through to each pixels.
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            float REDX, BLUEX, GREENX, GREENY, REDY, BLUEY;
            REDX = BLUEX = GREENX = BLUEY = REDY = GREENY = 0.0;
            for (int a = 0; a < 3; a++)
            {
                for (int b = 0; b < 3; b++)
                {
                    if ((i - 1) + a < 0 || (i - 1) + a > height - 1 || (j - 1) + b < 0 || (j - 1) + b > width - 1)
                    {
                        // if there are -> continue.
                        continue;
                    }

                    // Calculate RGB of Gx value.
                    REDX += image[(i - 1) + a][(j - 1) + b].rgbtRed * GX[a][b];
                    BLUEX += image[(i - 1) + a][(j - 1) + b].rgbtBlue * GX[a][b];
                    GREENX += image[(i - 1) + a][(j - 1) + b].rgbtGreen * GX[a][b];

                    // Calculate RGB of Gy value.
                    REDY += image[(i - 1) + a][(j - 1) + b].rgbtRed * GY[a][b];
                    BLUEY += image[(i - 1) + a][(j - 1) + b].rgbtBlue * GY[a][b];
                    GREENY += image[(i - 1) + a][(j - 1) + b].rgbtGreen * GY[a][b];
                }
            }

            // Run the algorithm for calculate main value of RGB.
            int RED = power(REDX, REDY);
            int BLUE = power(BLUEX, BLUEY);
            int GREEN = power(GREENX, GREENY);

            // Change the RGB value of copy to new value, which is calculated from algorithm.
            copy[i][j].rgbtRed = RED;
            copy[i][j].rgbtBlue = BLUE;
            copy[i][j].rgbtGreen = GREEN;


        }
    }

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            // Updata the value in the "image.bmp" file.
            image[i][j].rgbtRed = copy[i][j].rgbtRed;
            image[i][j].rgbtBlue = copy[i][j].rgbtBlue;
            image[i][j].rgbtGreen = copy[i][j].rgbtGreen;
        }
    }
    return;
}
