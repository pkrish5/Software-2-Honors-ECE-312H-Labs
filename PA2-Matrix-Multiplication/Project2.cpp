// matrix-multiplication <Project2.cpp>
// ECE 312 Project 2 submission by
// Pranav Krishnan
// PK23377
// Slip days used: <0>
// Spring 2025

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include "MatrixMultiply.h"

// created my own malloc function to check if it fails like in class
void* my_malloc(size_t size) {
    void* ptr = malloc(size);
    if (!ptr) {
        fprintf(stderr, "Malloc failed ");
        exit(EXIT_FAILURE);
    }
    return ptr;
}



void multiplyMatrices(
        double a[],
        const uint32_t a_rows,
        const uint32_t a_cols,
        double b[],
        const uint32_t b_cols,
        double c[]) {
    // https://en.wikipedia.org/wiki/Row-_and_column-major_order

    // Ensure all vals C is zero before performing multiplication
    for (uint32_t y = 0; y < a_rows; y++) {
        for (uint32_t x = 0; x < b_cols; x++) {
            c[y * b_cols + x] = 0;
        }
    }
    for(uint32_t i = 0; i <a_rows; i++){
        for(uint32_t k = 0; k < a_cols; k++){
            double a_val = a[i*a_cols + k];
        for(uint32_t j = 0; j < b_cols; j++){
            
                c[i*b_cols+j] += a_val * b[k*b_cols + j];

            }
        }
    }
    


}




double** multiplyMatricesPtr(//inputs for function
        double** a,
        const uint32_t a_rows,
        const uint32_t a_cols,
        double** b,
        const uint32_t b_cols) {
            //code from class to create matrix
              double **c = (double **)my_malloc(a_rows * sizeof(double *));
        
                for (uint32_t i = 0; i < a_rows; i++) {//creates dynamicly sized matrix
                c[i] = (double *)my_malloc(b_cols * sizeof(double));
                }
                if (!a || !b || !c) {  // makes sure pointer isnt null before doing anything
                    fprintf(stderr, "Matrix ptr is null.\n");
                    exit(EXIT_FAILURE);
                }


                //Clear c to set it all to 0
                for (uint32_t i = 0; i < a_rows; i++) {
                for (uint32_t j = 0; j < b_cols; j++) {
                    c[i][j] = 0;
                    }
                }
                
                //multiply the matricies
           for(uint32_t i = 0; i < a_rows; i++){
                    for (uint32_t k = 0; k < a_cols; k++){
                        double a_val = a[i][k];
                        for(uint32_t j = 0; j< b_cols; j++){
                            c[i][j] += a_val * b[k][j];
                    }  
                }
           }             
    return c;
}

// https://en.wikipedia.org/wiki/Matrix_(mathematics)#Submatrix
double** createSubMatrix(
         double** a,
         const uint32_t a_rows,
         const uint32_t a_cols,
		 const uint32_t row_x, 
		 const uint32_t col_y) {
                double **c = (double **)my_malloc(( a_rows - 1) * sizeof(double *));
                for (uint32_t i = 0; i < (a_rows - 1); i++) {
                    c[i] = (double *)my_malloc((a_cols - 1) * sizeof(double));
              
         }
            
                
                uint32_t x = 0, y = 0;
                for (uint32_t i = 0; i < a_rows;  i++){
                    if (i != row_x){// not the last row
                    
                    y = 0;// goes back to the top of the row
                    for (uint32_t j = 0; j < a_cols; j++){
                        
                    if (j != col_y) { // not the last column
                        c[x][y] = a[i][j];
                        y++;
                        }



                    }
                    x++;
                    }


                }
    return c;
}
