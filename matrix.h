#ifndef MATRIX_H
#define MATRIX_H

// matrix struct 

typedef struct{
    double *data;
    int rows;
    int cols;
} Matrix;

// declaring functions
Matrix load_csv(char* filename);
Matrix multiply(Matrix A, Matrix B);
Matrix transpose(Matrix A);
Matrix subtract(Matrix A, Matrix B);
Matrix scalar_multiply(Matrix A, double scalar);
void scale_features(Matrix X, double *means, double *stds);
void apply_scaling(Matrix X, double *means, double *stds);

#endif