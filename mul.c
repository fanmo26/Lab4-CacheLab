/*
 * mul.c - Matrix multiply C = A * B
 *
 * Each multiply function must have a prototype of the form:
 * void mul(int M, int N, int A[N][M], int B[M][N], int C[N][N]);
 *
 * A multiply function is evaluated by counting the number of misses
 * on a 1KB direct mapped cache with a block size of 32 bytes.
 */
#include <stdio.h>
#include "cachelab.h"

int is_mul(int M, int N, int A[N][M], int B[M][N], int C[N][N]);

/*
 * mul_submit - This is the solution multiply function that you will be
 *     graded on for Part C of the assignment. Do not change the
 *     description string "Multiply submission", as the driver searches
 *     for that string to identify the multiply function to be graded.
 *     C starts out holding garbage, so every element of C must be written.
 */
char mul_submit_desc[] = "Multiply submission";

void mul_submit(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, l;
    int t0, t1, t2, t3;
    int t4, t5, t6, t7;
    int t8, t9, t10, t11;
    int a0, a1, a2, b0;

    if (M == 32 && N == 32)
    {
        // 3 x 4 blocking
        for (i = 0; i + 2 < N; i += 3)
        {
            for (j = 0; j < N; j += 4)
            {
                t0 = t1 = t2 = t3 = 0;
                t4 = t5 = t6 = t7 = 0;
                t8 = t9 = t10 = t11 = 0;

                for (k = 0; k < M; k++)
                {
                    a0 = A[i][k];
                    a1 = A[i + 1][k];
                    a2 = A[i + 2][k];

                    b0 = B[k][j];
                    t0 += a0 * b0;
                    t4 += a1 * b0;
                    t8 += a2 * b0;

                    b0 = B[k][j + 1];
                    t1 += a0 * b0;
                    t5 += a1 * b0;
                    t9 += a2 * b0;

                    b0 = B[k][j + 2];
                    t2 += a0 * b0;
                    t6 += a1 * b0;
                    t10 += a2 * b0;

                    b0 = B[k][j + 3];
                    t3 += a0 * b0;
                    t7 += a1 * b0;
                    t11 += a2 * b0;
                }

                C[i][j] = t0;
                C[i][j + 1] = t1;
                C[i][j + 2] = t2;
                C[i][j + 3] = t3;

                C[i + 1][j] = t4;
                C[i + 1][j + 1] = t5;
                C[i + 1][j + 2] = t6;
                C[i + 1][j + 3] = t7;

                C[i + 2][j] = t8;
                C[i + 2][j + 1] = t9;
                C[i + 2][j + 2] = t10;
                C[i + 2][j + 3] = t11;
            }
        }

        // Remaining two rows
        for (l = i; l < N; l++)
        {
            for (j = 0; j < N; j += 8)
            {
                t0 = t1 = t2 = t3 = 0;
                t4 = t5 = t6 = t7 = 0;

                for (k = 0; k < M; k++)
                {
                    a0 = A[l][k];

                    t0 += a0 * B[k][j];
                    t1 += a0 * B[k][j + 1];
                    t2 += a0 * B[k][j + 2];
                    t3 += a0 * B[k][j + 3];
                    t4 += a0 * B[k][j + 4];
                    t5 += a0 * B[k][j + 5];
                    t6 += a0 * B[k][j + 6];
                    t7 += a0 * B[k][j + 7];
                }

                C[l][j] = t0;
                C[l][j + 1] = t1;
                C[l][j + 2] = t2;
                C[l][j + 3] = t3;
                C[l][j + 4] = t4;
                C[l][j + 5] = t5;
                C[l][j + 6] = t6;
                C[l][j + 7] = t7;
            }
        }
    }
    else
    {
        for (i = 0; i < N; i++)
        {
            for (j = 0; j < N; j++)
            {
                t0 = 0;
                for (k = 0; k < M; k++)
                    t0 += A[i][k] * B[k][j];

                C[i][j] = t0;
            }
        }
    }
}


/*
 * mul - A simple baseline multiply function, not optimized for the cache.
 */
char mul_desc[] = "Simple i-j-k multiply";
void mul(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, tmp;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            tmp = 0;
            for (k = 0; k < M; k++)
                tmp += A[i][k] * B[k][j];
            C[i][j] = tmp;
        }
    }
}

/*
 * registerFunctions - This function registers your multiply functions
 *     with the driver. At runtime, the driver will evaluate each of the
 *     registered functions and summarize their performance. This is a
 *     handy way to experiment with different multiply strategies.
 */
void registerFunctions()
{
    /* Register your solution function */
    registerMulFunction(mul_submit, mul_submit_desc);

    /* Register any additional multiply functions */
    registerMulFunction(mul, mul_desc);
}

/*
 * is_mul - This helper function checks if C is the product of A and B.
 *     You can check the correctness of your multiply by calling it
 *     before returning from the multiply function.
 */
int is_mul(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, num;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            num = 0;
            for (k = 0; k < M; k++)
                num += A[i][k] * B[k][j];
            if (num != C[i][j])
                return 0;
        }
    }
    return 1;
}
