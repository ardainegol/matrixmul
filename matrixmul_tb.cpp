#include <iostream>
#include "matrixmul.h"
using namespace std;


int main(int argc, char **argv)
{
   static mat_a_t in_mat_a[MAT_A_ROWS][MAT_A_COLS];
   static mat_b_t in_mat_b[MAT_B_ROWS][MAT_B_COLS];

   for (int i = 0; i < MAT_A_ROWS; i++)
      for (int j = 0; j < MAT_A_COLS; j++)
         in_mat_a[i][j] = ((i * 7 + j * 3) % 33) - 16;

   for (int i = 0; i < MAT_B_ROWS; i++)
      for (int j = 0; j < MAT_B_COLS; j++)
         in_mat_b[i][j] = ((i * 5 + j * 11) % 33) - 16;


   matmode_t mode;
   static result_t hw_result[MAT_A_ROWS][MAT_B_COLS] = {};
   static result_t sw_result[MAT_A_ROWS][MAT_B_COLS] = {};
   result_t hw_result_vec[MAT_A_ROWS] = {};
   result_t sw_result_vec[MAT_A_ROWS] = {};
   int err_cnt = 0;
   int hw_done;


   // software matrix multiply
   // Iterate over the rows of the A matrix
   for(int i = 0; i < MAT_A_ROWS; i++) {
      for(int j = 0; j < MAT_B_COLS; j++) {
         // Iterate over the columns of the B matrix
         sw_result[i][j] = 0;
         // Do the inner product of a row of A and col of B
         for(int k = 0; k < MAT_B_ROWS; k++) {
            sw_result[i][j] += in_mat_a[i][k] * in_mat_b[k][j];
         }
      }
   }


   // software matrix vector multiply
   for(int i = 0; i < MAT_A_ROWS; i++) {
      sw_result_vec[i] = 0;
      for(int j = 0; j < MAT_B_ROWS; j++){
         sw_result_vec[i] += in_mat_a[i][j] * in_mat_b[j][0];
      }
   }


#ifdef HW_COSIM


   hw_done = 0;
   mode = 0;
   matrixmul(in_mat_a, in_mat_b, hw_result, hw_result_vec, mode, &hw_done);
#endif


   // hardware matrix matrix multiply
   cout << "matrix matrix multiply {" << endl;


   for (int i = 0; i < MAT_A_ROWS; i++) {
      cout << "{";
      for (int j = 0; j < MAT_B_COLS; j++) {
#ifdef HW_COSIM
         cout << hw_result[i][j];
         // Check HW result against SW
         if (hw_result[i][j] != sw_result[i][j]) {
            err_cnt++;
            cout << "*";
         }
#else
         cout << sw_result[i][j];
#endif
         if (j == MAT_B_COLS - 1)
            cout << "}" << endl;
         else
            cout << ",";
      }
   }
   cout << "}" << endl;


#ifdef HW_COSIM


   hw_done = 0;
   mode = 1;
   matrixmul(in_mat_a, in_mat_b, hw_result, hw_result_vec, mode, &hw_done);
#endif


// hardware matrix vector multiply
   cout << "matrix vector multiply {" << endl;


   for (int i = 0; i < MAT_A_ROWS; i++) {
#ifdef HW_COSIM
      cout << hw_result_vec[i];
         // Check HW result against SW
      if (hw_result_vec[i] != sw_result_vec[i]) {
         err_cnt++;
         cout << "*";
      }
#else
         cout << sw_result_vec[i];
#endif
      if (i == MAT_A_ROWS - 1)
         cout << "}" << endl;
      else
         cout << ",";
   }
   cout << "}" << endl;


#ifdef HW_COSIM
   if (err_cnt)
      cout << "Error: " << err_cnt << " mismatches detected" << endl;
   else
      cout << "Test passed." << endl;
#endif
   return err_cnt;
}

