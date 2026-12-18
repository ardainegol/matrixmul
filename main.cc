#include <cmath>
#include <iostream>

// .h file from export to IP Creator from VitisHLS. This file is in the repository added to Vitis
#include "xmatrixmul.h"


// IMPORTANT HLS t_int HW instance - Needed pointer - see the xt_int.h file
XMatrixmul Matrixmul;

// Memory map file
#include <xparameters.h>

// The Xilinx time function file for measuring ARM core cycles
#include <xiltimer.h>

// Used by C++ for the print command cout
using namespace std;

// Matrix size definitions
#define MAT_N 16
#define MAT_A_ROWS MAT_N
#define MAT_A_COLS MAT_N
#define MAT_B_ROWS MAT_N
#define MAT_B_COLS MAT_N

// Mode values
#define MODE_MAT 0
#define MODE_VEC 1

// actual MAIN control program running on ARM processor PS
int main()
{
    cout << "--- Start of the Program ---" << endl;


    static int a[MAT_A_ROWS * MAT_A_COLS];
    static int b[MAT_B_ROWS * MAT_B_COLS];

    for (int r = 0; r < MAT_A_ROWS; r++)
        for (int c = 0; c < MAT_A_COLS; c++)
            a[r * MAT_A_COLS + c] = ((r * 7 + c * 3) % 33) - 16;

    for (int r = 0; r < MAT_B_ROWS; r++)
        for (int c = 0; c < MAT_B_COLS; c++)
            b[r * MAT_B_COLS + c] = ((r * 5 + c * 11) % 33) - 16;

    static int hw_result_mat[MAT_A_ROWS * MAT_B_COLS];
    static int hw_result_vec[MAT_A_ROWS];
    static int sw_result_mat[MAT_A_ROWS * MAT_B_COLS];
    static int sw_result_vec[MAT_A_ROWS];


    // Variables for timing and counts used for application cycle counts and timing
    unsigned long long tt;
    int i, j, k, tt_print;
    int err_cnt = 0;
    double tt_seconds;
    double pl_time_mat, pl_time_vec;
    double ps_time_mat, ps_time_vec;
    XTime start_time_co;
    XTime stop_time_co;

    tt_seconds = (double) COUNTS_PER_SECOND;

    // Initialize the PL accelerator
    XMatrixmul_Initialize(&Matrixmul, 0);

    // mode = 0
    // matrix-matrix on PL
    XTime_GetTime(&start_time_co);

    XMatrixmul_Write_a_Words(&Matrixmul, 0, (word_type*)a, MAT_A_ROWS * MAT_A_COLS);
    XMatrixmul_Write_b_Words(&Matrixmul, 0, (word_type*)b, MAT_B_ROWS * MAT_B_COLS);
    XMatrixmul_Set_mode(&Matrixmul, MODE_MAT);

    XMatrixmul_Start(&Matrixmul);

    // Polling loop to wait for PL to complete.
    do {
    } while (!XMatrixmul_IsDone(&Matrixmul));
    XMatrixmul_Read_res_mat_Words(&Matrixmul, 0, (word_type*)hw_result_mat, MAT_A_ROWS * MAT_B_COLS);

    XTime_GetTime(&stop_time_co);

    tt = stop_time_co - start_time_co;
    tt_print = (unsigned) tt;
    pl_time_mat = (double) tt_print / tt_seconds;

    // Software matrix-matrix on the ARM core
    XTime_GetTime(&start_time_co);
    for (i = 0; i < MAT_A_ROWS; i++) {
        for (j = 0; j < MAT_B_COLS; j++) {
            sw_result_mat[i * MAT_B_COLS + j] = 0;
            for (k = 0; k < MAT_B_ROWS; k++) {
                sw_result_mat[i * MAT_B_COLS + j] += (int) a[i * MAT_A_COLS + k] * (int) b[k * MAT_B_COLS + j];
            }
        }
    }
    XTime_GetTime(&stop_time_co);

    tt = stop_time_co - start_time_co;
    tt_print = (unsigned) tt;
    ps_time_mat = (double) tt_print / tt_seconds;

    // Check match
    cout << "Matrix-matrix hardware result = " << endl;
    for (i = 0; i < MAT_A_ROWS; i++) {
        for (j = 0; j < MAT_B_COLS; j++) {
            cout << (int) hw_result_mat[i * MAT_B_COLS + j];
            if ((int) hw_result_mat[i * MAT_B_COLS + j] != sw_result_mat[i * MAT_B_COLS + j]) {
                err_cnt++;
                cout << "*";
            }
            if (j < MAT_B_COLS - 1) cout << ",";
        }
        cout << endl;
    }
    cout << "Matrix-matrix software result = " << endl;
    for (i = 0; i < MAT_A_ROWS; i++) {
        for (j = 0; j < MAT_B_COLS; j++) {
            cout << sw_result_mat[i * MAT_B_COLS + j];
            if (j < MAT_B_COLS - 1) cout << ",";
        }
        cout << endl;
    }


    // mode = 1
    // matrix-vector on PL
    XTime_GetTime(&start_time_co);

    XMatrixmul_Write_a_Words(&Matrixmul, 0, (word_type*)a, MAT_A_ROWS * MAT_A_COLS);
    XMatrixmul_Write_b_Words(&Matrixmul, 0, (word_type*)b, MAT_B_ROWS * MAT_B_COLS);
    XMatrixmul_Set_mode(&Matrixmul, MODE_VEC);

    XMatrixmul_Start(&Matrixmul);

    do {
    } while (!XMatrixmul_IsDone(&Matrixmul));
    XMatrixmul_Read_res_vec_Words(&Matrixmul, 0, (word_type*)hw_result_vec, MAT_A_ROWS);

    XTime_GetTime(&stop_time_co);

    tt = stop_time_co - start_time_co;
    tt_print = (unsigned) tt;
    pl_time_vec = (double) tt_print / tt_seconds;

    // Software matrix-vector on the ARM core
    XTime_GetTime(&start_time_co);
    for (i = 0; i < MAT_A_ROWS; i++) {
        sw_result_vec[i] = 0;
        for (j = 0; j < MAT_B_ROWS; j++) {
            sw_result_vec[i] += (int) a[i * MAT_A_COLS + j] * (int) b[j * MAT_B_COLS + 0];
        }
    }
    XTime_GetTime(&stop_time_co);

    tt = stop_time_co - start_time_co;
    tt_print = (unsigned) tt;
    ps_time_vec = (double) tt_print / tt_seconds;

    // Check match
    cout << "Matrix-vector hardware result = " << endl;
    for (i = 0; i < MAT_A_ROWS; i++) {
        cout << (int) hw_result_vec[i];
        if ((int) hw_result_vec[i] != sw_result_vec[i]) {
            err_cnt++;
            cout << "*";
        }
        if (i < MAT_A_ROWS - 1) cout << ",";
    }
    cout << endl;
    cout << "Matrix-vector software result = " << endl;
    for (i = 0; i < MAT_A_ROWS; i++) {
        cout << sw_result_vec[i];
        if (i < MAT_A_ROWS - 1) cout << ",";
    }
    cout << endl;


    // Timing analysis
    cout << "Cycle counts per second for ARM core = " << tt_seconds << endl;

    cout << "Matrix-matrix: PL time (s) = " << pl_time_mat
         << ", PS time (s) = " << ps_time_mat
         << ", speedup (PS/PL) = " << ps_time_mat / pl_time_mat << endl;

    cout << "Matrix-vector: PL time (s) = " << pl_time_vec
         << ", PS time (s) = " << ps_time_vec
         << ", speedup (PS/PL) = " << ps_time_vec / pl_time_vec << endl;

    if (err_cnt == 0)
        cout << "Test passed." << endl;
    else
        cout << "Error: " << err_cnt << " mismatches detected" << endl;

    cout << "--- End of the Program ---" << endl;

    return err_cnt;
}

