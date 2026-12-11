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

void mul_submit(int M, int N, int A[N][M],
                int B[M][N], int C[N][N])
{
    int i, j, k, c, t;
    int sums[12];
    int a0, a1, a2, bv;

    if (M == 32 && N == 32) {

        // 每次计算C中的3×4子块
        for (i = 0; i < N; i += 3) {
            for (j = 0; j < N; j += 4) {

                for (t = 0; t < 12; t++) {
                    sums[t] = 0;
                }

                // 相邻列块交替正向、逆向遍历k
                for (k = ((j / 4) & 1) ? M - 1 : 0;
                     ((j / 4) & 1) ? k >= 0 : k < M;
                     k += ((j / 4) & 1) ? -1 : 1) {

                    // 一次读取A中的3个元素
                    a0 = A[i][k];
                    a1 = A[i + 1][k];
                    a2 = (i + 2 < N) ? A[i + 2][k] : 0;

                    // 每个B元素复用于3个乘加
                    for (c = 0; c < 4; c++) {
                        bv = B[k][j + c];

                        sums[c]     += a0 * bv;
                        sums[4 + c] += a1 * bv;

                        if (i + 2 < N) {
                            sums[8 + c] += a2 * bv;
                        }
                    }
                }

                // 计算完成后集中写回C
                for (c = 0; c < 4; c++) {
                    C[i][j + c] = sums[c];
                    C[i + 1][j + c] = sums[4 + c];

                    if (i + 2 < N) {
                        C[i + 2][j + c] = sums[8 + c];
                    }
                }
            }
        }

    } else {
        // 其他尺寸的通用实现
        for (i = 0; i < N; i++) {
            for (j = 0; j < N; j++) {
                C[i][j] = 0;

                for (k = 0; k < M; k++) {
                    C[i][j] += A[i][k] * B[k][j];
                }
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
