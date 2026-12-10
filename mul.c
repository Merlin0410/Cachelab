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
    int a,b,c,t00,t01,t02,t03,t10,t11,t12,t13,t20,t21,t22,t23;
    for(int i=0;i<N;i+=3) for(int j=0;j<N;j+=4) {
        t00=t01=t02=t03=t10=t11=t12=t13=t20=t21=t22=t23=0;
        for(int k=0;k<M;k++) {
            a=A[i][k]; b=i+1<N?A[i+1][k]:0; c=i+2<N?A[i+2][k]:0;
            if(j+0<N) { t00+=a*B[k][j+0]; t10+=b*B[k][j+0]; t20+=c*B[k][j+0]; }
            if(j+1<N) { t01+=a*B[k][j+1]; t11+=b*B[k][j+1]; t21+=c*B[k][j+1]; }
            if(j+2<N) { t02+=a*B[k][j+2]; t12+=b*B[k][j+2]; t22+=c*B[k][j+2]; }
            if(j+3<N) { t03+=a*B[k][j+3]; t13+=b*B[k][j+3]; t23+=c*B[k][j+3]; }
        }
        if(i+0<N && j+0<N) C[i+0][j+0]=t00;
        if(i+0<N && j+1<N) C[i+0][j+1]=t01;
        if(i+0<N && j+2<N) C[i+0][j+2]=t02;
        if(i+0<N && j+3<N) C[i+0][j+3]=t03;
        if(i+1<N && j+0<N) C[i+1][j+0]=t10;
        if(i+1<N && j+1<N) C[i+1][j+1]=t11;
        if(i+1<N && j+2<N) C[i+1][j+2]=t12;
        if(i+1<N && j+3<N) C[i+1][j+3]=t13;
        if(i+2<N && j+0<N) C[i+2][j+0]=t20;
        if(i+2<N && j+1<N) C[i+2][j+1]=t21;
        if(i+2<N && j+2<N) C[i+2][j+2]=t22;
        if(i+2<N && j+3<N) C[i+2][j+3]=t23;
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
