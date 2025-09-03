// The purpose of this file is to implement primary functions which are directly related to arithmetic operations library
// CODE: Include necessary libraries
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "myAO.h"

#define tol 1e-12

void freeMatrix(double** matrix, int rows) 
{
    if (matrix == 0) return;

    // CODE: free the memory for a given matrix
    for (int i = 0; i < rows; i++)
        free(matrix[i]);

    free(matrix);
}

double** allocateMatrix(int rows, int cols) {
    // CODE: allocate the memory of a matrix with rows*cols size
    // Make sure you program handle potential errors
    // For example, if the memory allocation fails in the middle of way, you must deallocate what was allocated so far before exit(1)
    
    if (rows <= 0 || cols <= 0)
    {
        printf("Error: matrix dimensions cannot be negative\n");
        return 0;
    }

    double** matrix = malloc(rows * sizeof(double*));

    if (matrix == 0)
    {
        printf("Error: memory allocation failed\n");
        return 0;
    }

    for (int i = 0; i < rows; i++)
    {
        matrix[i] = malloc(cols * sizeof(double));

        if (matrix[i] == 0)
        {
            printf("Error: memory allocation failed\n");
            freeMatrix(matrix, i);
            return 0;
        }
    }

    return matrix; // matrix is a pointer to pointer (2D array). 
}

int isZero(float x) { return fabs(x) < tol; }

int existsNonZero(double* A, int mA)
{
    for (int i = 0; i < mA; i++)
        if (!isZero(A[i])) return 1;

    return 0;
}

// CODE: Implement addMatrices() function
double** addMatrices(double **A, double **B, int nA, int mA, int nB, int mB) 
{    
    if (nA != nB || mA != mB) 
    {
        printf("Error: Matrix addition requires same dimensions.\n");
        return 0;
    }

    double **C = allocateMatrix(nA, mA);

    for (int i = 0; i < nA; i++)
        for (int j = 0; j < mA; j++)
            C[i][j] = A[i][j] + B[i][j];

    return C;
}

// CODE: Implement subtractMatrices() function
double** subtractMatrices(double **A, double **B, int nA, int mA, int nB, int mB) {
    
    if (nA != nB || mA != mB) 
    {
        printf("Error: Matrix subtraction requires same dimensions.\n");
        return 0;
    }

    double **C = allocateMatrix(nA, mA);

    for (int i = 0; i < nA; i++)
        for (int j = 0; j < mA; j++)
            C[i][j] = A[i][j] - B[i][j];

    return C;
}

// CODE: Implement multiplicationMatrices() function
double** multiplicationMatrices(double **A, double **B, int nA, int mA, int nB, int mB) 
{
    if (mA != nB) 
    {
        printf("Error: Matrix multiplication requires the number of rows on matrix A to be equal to the number of columns of matrix B.\n");
        return 0;
    }

    double **C = allocateMatrix(nA, mB);

    if (C == 0) return 0;

    for (int i = 0; i < nA; i++)
        for (int j = 0; j < mB; j++)
        {
            C[i][j] = 0;
            for (int k = 0; k < nB; k++)
                C[i][j] += A[i][k] * B[k][j];
        }

    return C;
}

// CODE: Implement transposeMatrices() function
double** transposeMatrices(double **A, int nA, int mA) 
{
    double **C = allocateMatrix(mA, nA);

    if (C == 0) return 0;

    for (int i = 0; i < nA; i++)
        for (int j = 0; j < mA; j++)
            C[j][i] = A[i][j];

    return C;
}

// CODE: Implement SolveAxB() function
double** solveAxB(double **A, double **B, int nA, int mA, int nB, int mB)
{
    if (nA != nB || mB != 1)
    {
        printf("Error: Solving a system of equations requires the height of both matrices to be the same and the width of B to be one.\n");
        return 0;
    }
    
    // create matrices
    double** RRM = allocateMatrix(nA, mA + 1);  // matrix for row reduction
    double** x = allocateMatrix(mA, 1);         // output matrix
    int* pivots = malloc(mA * sizeof(int));     // pivot matrix (explained below)
    if (RRM == 0 || pivots == 0 || x == 0) 
    {
        freeMatrix(RRM, nA);
        freeMatrix(x, mA);
        free(pivots);
        return 0;
    }

    // populate the RRM matrix with all entries from A, and have the last
    // column be B
    for (int i = 0; i < nA; i++)
    {
        for (int j = 0; j < mA; j++)
            RRM[i][j] = A[i][j];
        
        RRM[i][mA] = B[i][0];
    }

    // the pivot matrix has indices representing the different columns
    // of RRM (except the last one which is the matrix B) that indicate whether or
    // not the column is a pivot column (is -1), and if so what row the 
    // pivot is in. 
    //
    // set all columns in pivot by default to free variables
    for (int i = 0; i < mA; i++)
    {
        pivots[i] = -1;
    }

    // declare a variable for the number of free variables so that we can
    // offset the row position by that number
    //
    // take this matrix for example:
    // [[1, 2, 5, 6],
    //  [0, 0, 3, 7],
    //  [0, 0, 4, 5]]
    //
    // we don't want to try to make a pivot at (2,2); we want to make a 
    // pivot at (1, 2). keeping track of the number of free variables allows 
    // us to do this by taking position (i - numOfFV, i)
    int numOfFV = 0;

    // row reduce
    for (int i = 0; i < mA && (i - numOfFV) < nA; i++)
    {
        // if the target is a 0, try to swap rows with a row that has a non-zero element in that column
        if (isZero(RRM[i - numOfFV][i]))
        {
            for (int j = i - numOfFV + 1; j < nA; j++)
                if (!isZero(RRM[j][i]))
                {
                    double* temp = RRM[i - numOfFV];
                    RRM[i - numOfFV] = RRM[j];
                    RRM[j] = temp;

                    break;
                }
        }
        
        // if it was successfully swapped with a row with a non-zero element,
        // or didn't need to be swapped in the first place,
        // set all elements below this one to 0 by subtracting rows
        if (!isZero(RRM[i - numOfFV][i]))
        {
            for (int j = i - numOfFV + 1; j < nA; j++)
            {
                double mult = RRM[j][i] / RRM[i - numOfFV][i];

                // explicitly set the entry directly below the pivot to 0
                // to avoid floating point errors
                RRM[j][i] = 0;

                for (int k = i + 1; k < mA + 1; k++)
                    RRM[j][k] -= mult * RRM[i - numOfFV][k];
            }
            pivots[i] = i - numOfFV;
        }
        // if not this column is a free variable, add to the count to offset
        // the row we're looking at
        else
            numOfFV++;
    }

    // make sure that for any zero rows that might exist, 
    // the value in b is also 0
    // else the system is unsolvable
    for (int i = nA - 1; i >= 0; i--)
    {
        if (existsNonZero(RRM[i], mA))
            break;

        if (!isZero(RRM[i][mA]))
        {
            printf("Error: This linear equation is unsolvable\n");
            freeMatrix(RRM, nA);
            freeMatrix(x, mA);
            free(pivots);
            return 0;
        }
    }

    // backtrace to find values for x
    for (int i = mA - 1; i >= 0; i--)
    {
        // if the column is a free variable, set it to whatever
        if (pivots[i] == -1)
        {
            x[i][0] = 0; // could be any real number
            continue;
        }

        // set a variable to the B row and subract the value of all 
        // the variables in the row that aren't pivots
        double sum = RRM[pivots[i]][mA];

        for (int j = mA - 1; j > i; j--)
        {
            sum -= RRM[pivots[i]][j] * x[j][0];
        }

        // divide by the value in the current row to obtain the value
        // of x corresponding to that column
        x[i][0] = sum / RRM[pivots[i]][i];
    }

    freeMatrix(RRM, nA);
    free(pivots);

    return x;
}