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
  Col: for (int j = 0; j < MAT_B_COLS; j++) {
    Product: for (int k = 0; k < MAT_B_ROWS; k++) {
    #if OPT_LEVEL == 2
    #pragma HLS PIPELINE II=4
    #endif
      Row: for (int i = 0; i < MAT_A_ROWS; i++) {
      #if OPT_LEVEL == 0
      #pragma HLS PIPELINE off
      #elif OPT_LEVEL == 1
      #pragma HLS PIPELINE II=4
      #elif OPT_LEVEL == 2
      #pragma HLS UNROLL factor=4
      #endif
        if (!mode || j == 0) {
          if (mode)
            res_vec[i] = (k == 0 ? 0 : res_vec[i]) + a[i][k] * b[k][j];
          else
            res_mat[i][j] = (k == 0 ? 0 : res_mat[i][j]) + a[i][k] * b[k][j];
        }
      }
    }
  }


  *done = 1;
}

