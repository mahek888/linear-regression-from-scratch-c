// mini-numpy from scratch

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "matrix.h"
#include <math.h>

Matrix multiply(Matrix A, Matrix B){
    
    if (A.cols != B.rows){
        printf("Dimension mismatch in multiply\n");
        exit(1);
    }

    Matrix result;
    result.rows = A.rows;
    result.cols = B.cols;
    result.data = (double *)malloc(result.rows * result.cols * sizeof(double));

    for (int i = 0; i < A.rows ; i++){
        for (int j = 0; j < B.cols; j++){
            double sum = 0;
            for (int k = 0; k < A.cols ; k++){
                sum += A.data[i*A.cols + k]*B.data[k*B.cols + j];
            }
            result.data[i*result.cols + j] = sum;
        }
    }
    return result;
}

Matrix transpose(Matrix A){
    Matrix result;
    result.rows = A.cols;
    result.cols = A.rows;
    result.data = (double *)malloc(result.rows * result.cols * sizeof(double));

    for (int i = 0; i<A.rows; i++){
        for (int j = 0; j<A.cols; j++){
            result.data[j*result.cols + i] = A.data[i*A.cols + j];
        }
    }
    return result; 
}

Matrix scalar_multiply(Matrix A, double scalar){
    Matrix result;
    result.rows = A.rows;
    result.cols = A.cols;
    result.data = (double *)malloc(result.rows * result.cols * sizeof(double));

    for (int i = 0; i < (A.rows * A.cols); i++){
        result.data[i] = A.data[i] * scalar;
    }
    return result;
}

Matrix subtract(Matrix A, Matrix B){

    if (A.rows != B.rows || A.cols != B.cols){
        printf("Dimension mismatch in subtraction\n");
        exit(1);    
    }

    Matrix result;
    result.rows = A.rows; // = B.rows
    result.cols = A.cols; // = B.cols
    result.data = (double *)malloc(result.rows * result.cols * sizeof(double));

    for (int i = 0; i < (A.rows * A.cols); i++){
        result.data[i] = A.data[i] - B.data[i];
    }
    return result;
}

void scale_features(Matrix X, double *means, double *stds){
    for (int col = 0; col < X.cols; col++){

        double mean = 0.0;

        for (int row = 0; row < X.rows; row++){
            mean += X.data[row*X.cols + col];
        }
        mean /= X.rows;

        means[col] = mean;

        double variance = 0.0;

        for (int row = 0; row<X.rows; row++){
            double diff = X.data[row*X.cols + col] - mean;
            variance += diff * diff;
        }

        variance /= X.rows;

        double std = sqrt(variance);

        if (std == 0) std = 1.0;

        stds[col] = std;

        for (int row = 0; row < X.rows; row++){
            X.data[row*X.cols + col] = (X.data[row*X.cols + col] - mean)/ std;

        }
    }
}

void apply_scaling(Matrix X, double *means, double *stds){
    for (int col = 0; col < X.cols; col++){
        for (int row = 0; row < X.rows; row++){
            X.data[row * X.cols + col] =
                (X.data[row * X.cols + col] - means[col]) / stds[col];
        }
    }
}