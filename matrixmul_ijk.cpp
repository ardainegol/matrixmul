#include "matrixmul.h"


void matrixmul(
      mat_a_t a[MAT_A_ROWS][MAT_A_COLS],
      mat_b_t b[MAT_B_ROWS][MAT_B_COLS],
      result_t res_mat[MAT_A_ROWS][MAT_B_COLS],
      result_t res_vec[MAT_A_ROWS],
      matmode_t mode,
      int *done)
{
#pragma HLS INTERFACE mode=s_axilite port=a
#pragma HLS INTERFACE mode=s_axilite port=b
#pragma HLS INTERFACE mode=s_axilite port=res_mat
#pragma HLS INTERFACE mode=s_axilite port=res_vec
#pragma HLS INTERFACE mode=s_axilite port=mode
#pragma HLS INTERFACE mode=s_axilite port=return
#pragma HLS INTERFACE mode=s_axilite port=done


  // mode = 0 means matrix-matrix mode
  // mode = 1 means matrix-vector mode
  Row: for (int i = 0; i < MAT_A_ROWS; i++) {
    Col: for (int j = 0; j < MAT_B_COLS; j++) {
    #if OPT_LEVEL == 2
    #pragma HLS PIPELINE II=4
    #endif
      if (!mode || j == 0) {
        sum_t sum = 0;
        Product: for (int k = 0; k < MAT_B_ROWS; k++) {
        #if OPT_LEVEL == 0
        #pragma HLS PIPELINE off
        #elif OPT_LEVEL == 1
        #pragma HLS PIPELINE II=4
        #elif OPT_LEVEL == 2
        #pragma HLS UNROLL factor=4
        #endif
          sum += a[i][k] * b[k][j];
        }
        if (mode)
          res_vec[i] = sum;
        else
          res_mat[i][j] = sum;
      }
    }
  }


  *done = 1;
}

