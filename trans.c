/*
 * trans.c - Matrix transpose B = A^T
 *
 * Each transpose function must have a prototype of the form:
 * void trans(int M, int N, int A[N][M], int B[M][N]);
 *
 * A transpose function is evaluated by counting the number of misses
 * on a 1KB direct mapped cache with a block size of 32 bytes.
 */
#include <stdio.h>
#include "cachelab.h"

int is_transpose(int M, int N, int A[N][M], int B[M][N]);

/*
 * transpose_submit - This is the solution transpose function that you
 *     will be graded on for Part B of the assignment. Do not change
 *     the description string "Transpose submission", as the driver
 *     searches for that string to identify the transpose function to
 *     be graded.
 */
char transpose_submit_desc[] = "Transpose submission";

void transpose_submit(int M, int N, int A[N][M], int B[M][N])
{
    int i, j, k;

    if (M == 32 && N == 32) {
        // 32×32矩阵：采用8×8分块
        for (i = 0; i < N; i += 8) {
            for (j = 0; j < M; j += 8) {

                // 逐行处理当前8×8子块
                for (k = i; k < i + 8; k++) {

                    // 一次读取A中连续的8个元素
                    int t0 = A[k][j];
                    int t1 = A[k][j + 1];
                    int t2 = A[k][j + 2];
                    int t3 = A[k][j + 3];
                    int t4 = A[k][j + 4];
                    int t5 = A[k][j + 5];
                    int t6 = A[k][j + 6];
                    int t7 = A[k][j + 7];

                    // 将8个元素写入B的对应位置
                    B[j][k] = t0;
                    B[j + 1][k] = t1;
                    B[j + 2][k] = t2;
                    B[j + 3][k] = t3;
                    B[j + 4][k] = t4;
                    B[j + 5][k] = t5;
                    B[j + 6][k] = t6;
                    B[j + 7][k] = t7;
                }
            }
        }
    } else if (M == 64 && N == 64) {
	    // 64×64矩阵：8×8分块，内部按4×4子块处理
	    for (i = 0; i < 64; i += 8) {
		for (j = 0; j < 64; j += 8) {

		    // 处理A中8×8块的上半部分
		    for (k = 0; k < 4; k++) {
			int t0 = A[i + k][j];
			int t1 = A[i + k][j + 1];
			int t2 = A[i + k][j + 2];
			int t3 = A[i + k][j + 3];
			int t4 = A[i + k][j + 4];
			int t5 = A[i + k][j + 5];
			int t6 = A[i + k][j + 6];
			int t7 = A[i + k][j + 7];

			B[j][i + k] = t0;
			B[j + 1][i + k] = t1;
			B[j + 2][i + k] = t2;
			B[j + 3][i + k] = t3;

			// 右上4×4子块的数据先暂存在B中
			B[j][i + k + 4] = t4;
			B[j + 1][i + k + 4] = t5;
			B[j + 2][i + k + 4] = t6;
			B[j + 3][i + k + 4] = t7;
		    }

		    // 将暂存的数据移至正确位置并处理A的左下4×4子块
		    for (k = 0; k < 4; k++) {
			int t0 = B[j + k][i + 4];
			int t1 = B[j + k][i + 5];
			int t2 = B[j + k][i + 6];
			int t3 = B[j + k][i + 7];

			int t4 = A[i + 4][j + k];
			int t5 = A[i + 5][j + k];
			int t6 = A[i + 6][j + k];
			int t7 = A[i + 7][j + k];

			B[j + k][i + 4] = t4;
			B[j + k][i + 5] = t5;
			B[j + k][i + 6] = t6;
			B[j + k][i + 7] = t7;

			B[j + 4 + k][i] = t0;
			B[j + 4 + k][i + 1] = t1;
			B[j + 4 + k][i + 2] = t2;
			B[j + 4 + k][i + 3] = t3;
		    }

		    // 处理A的右下4×4子块
		    for (k = 4; k < 8; k++) {
			int t0 = A[i + k][j + 4];
			int t1 = A[i + k][j + 5];
			int t2 = A[i + k][j + 6];
			int t3 = A[i + k][j + 7];

			B[j + 4][i + k] = t0;
			B[j + 5][i + k] = t1;
			B[j + 6][i + k] = t2;
			B[j + 7][i + k] = t3;
		    }
		}
	    } 
    } 
	// else {
	//     // 61×67矩阵：采用16×16分块
	//     int l;

	//     for (i = 0; i < N; i += 16) {
	// 	for (j = 0; j < M; j += 16) {
	// 	    for (k = i; k < i + 16 && k < N; k++) {
	// 		for (l = j; l < j + 16 && l < M; l++) {
	// 		    B[l][k] = A[k][l];
	// 		}
	// 	    }
	// 	}
	//     }
	// }
	
	else {
		// 61×67矩阵：寄存器微分块与访存重排
		int a0, a1, a2, a3, a4, a5, a6, a7;

		// 1. 处理A的前60行、前60列
		for (i = 0; i < 60; i += 20) {
			for (j = 0; j < 60; j += 4) {
				for (k = i; k < i + 20; k += 2) {

					// 先连续读取相邻两行，每行4个元素
					a0 = A[k][j];
					a1 = A[k][j + 1];
					a2 = A[k][j + 2];
					a3 = A[k][j + 3];

					a4 = A[k + 1][j];
					a5 = A[k + 1][j + 1];
					a6 = A[k + 1][j + 2];
					a7 = A[k + 1][j + 3];

					// 再集中写入B，每次写相邻两个元素
					B[j][k] = a0;
					B[j][k + 1] = a4;

					B[j + 1][k] = a1;
					B[j + 1][k + 1] = a5;

					B[j + 2][k] = a2;
					B[j + 2][k + 1] = a6;

					B[j + 3][k] = a3;
					B[j + 3][k + 1] = a7;
				}
			}
		}

		// 2. 处理A的最后一列：A[0..66][60]
		for (i = 0; i < 67; i++) {
			B[60][i] = A[i][60];
		}

		// 3. 处理A的最后7行、前60列
		for (j = 0; j < 60; j++) {
			a0 = A[60][j];
			a1 = A[61][j];
			a2 = A[62][j];
			a3 = A[63][j];
			a4 = A[64][j];
			a5 = A[65][j];
			a6 = A[66][j];

			// 写入B中同一行的连续7个位置
			B[j][60] = a0;
			B[j][61] = a1;
			B[j][62] = a2;
			B[j][63] = a3;
			B[j][64] = a4;
			B[j][65] = a5;
			B[j][66] = a6;
		}
	}


}


/*
 * You can define additional transpose functions below. We've defined
 * a simple one below to help you get started.
 */

/*
 * trans - A simple baseline transpose function, not optimized for the cache.
 */
char trans_desc[] = "Simple row-wise scan transpose";
void trans(int M, int N, int A[N][M], int B[M][N])
{
    int i, j, tmp;

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            tmp = A[i][j];
            B[j][i] = tmp;
        }
    }

}

/*
 * registerFunctions - This function registers your transpose
 *     functions with the driver.  At runtime, the driver will
 *     evaluate each of the registered functions and summarize their
 *     performance. This is a handy way to experiment with different
 *     transpose strategies.
 */
void registerFunctions()
{
    /* Register your solution function */
    registerTransFunction(transpose_submit, transpose_submit_desc);

    /* Register any additional transpose functions */
    registerTransFunction(trans, trans_desc);

}

/*
 * is_transpose - This helper function checks if B is the transpose of
 *     A. You can check the correctness of your transpose by calling
 *     it before returning from the transpose function.
 */
int is_transpose(int M, int N, int A[N][M], int B[M][N])
{
    int i, j;

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; ++j) {
            if (A[i][j] != B[j][i]) {
                return 0;
            }
        }
    }
    return 1;
}

