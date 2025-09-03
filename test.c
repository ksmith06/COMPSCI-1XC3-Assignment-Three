// CODE: Include necessary libraries
#include <stdlib.h>
#include <stdio.h>
#include "myAO.h"
#include "utility.h"

int main(int argc, char *argv[]) 
{

    // CODE: A. Check the inputs and based given operation
    //          0. print error and exit if inputs are invalid
    //          1. save the inputs
    //          2. allocate the memory, for A & B or just A, using allocateMatrix()
    //          Note: if operator is 'T' then it is just A
    //          3. initialize the matrix(ces) using fillRandom()
    //          4. print matrix(ces)
    
    if (argc < 3)
    {
        printf("Error: Too few arguments");
        return 1;
    }

    char print_flag = argv[1][0] - '0';
    if (!(print_flag == 0 || print_flag == 1))
    {
        printf("Error: invalid print flag");
        return 1;
    }

    char op = argv[2][0];
    if (!(op == '+' || op == '-' || op == '*' || op == 'T' || op == 's'))
    {
        printf("Error: invalid operation");
        return 1;
    }

    if (!(argc == 7 || (op == 'T' && argc == 5)))
    {
        printf("Error: Invalid number of arguments"); // maybe seperate into too many and too few
        return 1;
    }

    int nA, mA, nB, mB;
    double** A;
    double** B;

    nA = atoi(argv[3]);
    mA = atoi(argv[4]);

    A = allocateMatrix(nA, mA);
    if (A == 0)
        return 1;
    fillRandom(A, nA, mA);

    if (op != 'T')
    {
        nB = atoi(argv[5]);
        mB = atoi(argv[6]);

        B = allocateMatrix(nB, mB);
        if (B == 0)
            return 1;
        fillRandom(B, nB, mB);
    }
    
    // CODE: B. call the corresponding function based on given Operation (`Op`), such as
    double **result = 0; // the memory allocation will happen within functions
    int nResult, mResult;

    // run appropriate fxn and set dimensions of the matrix
    if (op == '+') 
    {
        result = addMatrices(A, B, nA, mA, nB, mB);
        nResult = nA;
        mResult = mA;
    } 
    else if (op == '-') 
    {
        result = subtractMatrices(A, B, nA, mA, nB, mB);
        nResult = nA;
        mResult = mA;
    } 
    else if (op == '*')
    {
        result = multiplicationMatrices(A, B, nA, mA, nB, mB);
        nResult = nA;
        mResult = mB;
    }
    else if (op == 'T')
    {
        result = transposeMatrices(A, nA, mA);
        nResult = mA;
        mResult = nA;
    }
    else if (op == 's')
    {
        result = solveAxB(A, B, nA, mA, nB, mB);
        nResult = mA;
        mResult = 1;
    }
    // CODE: Expand the above if statement for:
    //          1. multiplicationMatrices()
    //          2. transposeMatrices()
    //          3. SolveAxB()


    // CODE: C. depending on `print_flag` and `op` print matrices

    // error message displayed within fxn
    if (result == 0)
        return 1;
    
    // if the user wants to print the results
    if (print_flag)
    {
        printf("Matrix A:\n");
        printMatrix(A, nA, mA);

        if (op != 'T')
        {
            printf("\nMatrix B:\n");
            printMatrix(B, nB, mB);
        }

        printf("\nResult:\n");
        printMatrix(result, nResult, mResult);
    }

    // CODE: D. deallocate the memory
    freeMatrix(A, nA);
    freeMatrix(result, nResult);

    if (op != 'T')
        freeMatrix(B, nB);

    return 0;
}