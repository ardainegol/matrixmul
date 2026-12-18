#ifndef __MATRIXMUL_H__
#define __MATRIXMUL_H__

#include <ap_int.h>
using namespace std;

// Uncomment this line to compare TB vs HW C-model and/or RTL
//#define HW_COSIM

#ifndef MAT_N
#define MAT_N 4
#endif

#ifndef OPT_LEVEL
#define OPT_LEVEL 0
#endif

#define MAT_A_ROWS MAT_N
#define MAT_A_COLS MAT_N
#define MAT_B_ROWS MAT_N
#define MAT_B_COLS MAT_N

typedef int mat_a_t;
typedef int mat_b_t;
typedef int result_t;
typedef bool matmode_t;
typedef int sum_t;
typedef int*done;


// Prototype of top level function for C-synthesis
void matrixmul(
      mat_a_t a[MAT_A_ROWS][MAT_A_COLS],
      mat_b_t b[MAT_B_ROWS][MAT_B_COLS],
      result_t res_mat[MAT_A_ROWS][MAT_B_COLS],
      result_t res_vec[MAT_A_ROWS],
      matmode_t mode,
      int *done);

#endif // __MATRIXMUL_H__ not defined

