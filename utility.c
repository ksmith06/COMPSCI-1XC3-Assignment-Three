/* The purpose of this source code is implement functions that are NOT directly related to arithmetic operation library.
The functions implemented here and declared in utility.h are used only for our test cases.
For example, fillRandom() is used to randomly initialize inputs A and B. However, usually the A and B are given by program or user */
// CODE: Include necessary libraries
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include "utility.h"

int seedSet = 0;
void printNSpaces(int n);

void fillRandom(double **matrix, int rows, int cols) 
{
    // NOTE: if you are testing you might want to generate random numbers that are reproducible
    // For example with srand(42) and Using 42 (or any fixed number) ensures repeatable results
    if (!seedSet)
    {
        seedSet = 1;
        srand(time(NULL));
    }

    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            matrix[i][j] = (rand() % 21) - 10; // Generates values from -10 to +10
}

void printMatrix(double **matrix, int rows, int cols) 
{
    printf("┌");
    printNSpaces(cols * 8 + 1);
    printf("┐\n");

    for (int i = 0; i < rows; i++) 
    {
        printf("│ ");

        for (int j = 0; j < cols; j++)
            printf("%7.2f ", matrix[i][j]);
        printf("│\n");
    }

    printf("└");
    printNSpaces(cols * 8 + 1);
    printf("┘\n");
}

void printNSpaces(int n)
{
    for (int i = 0; i < n; i++)
        printf(" ");
}