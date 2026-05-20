#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "matrix.h"

// init weights
Matrix init_weights(int num_features){
    Matrix W;
    W.rows = num_features;
    W.cols = 1;
    W.data = (double *)malloc(W.rows * W.cols * sizeof(double));
    for (int i = 0; i < W.rows * W.cols; i++){
        W.data[i] = ((double)rand()/RAND_MAX)*0.01;
    }
    return W;
}


// main

int main(){
    srand(time(NULL));

    // loading data
    Matrix X = load_csv("train_features.csv");
    Matrix Y = load_csv("train_labels.csv");

    double *means = malloc(X.cols * sizeof(double));
    double *stds  = malloc(X.cols * sizeof(double));

    scale_features(X, means, stds);

    // init weights
    Matrix W = init_weights(X.cols);

    // hyperparameters
    double alpha = 0.01;
    int iterations = 1000;
    int m = X.rows;
    double b = 0.0;

    // train
    for (int iter=0; iter<iterations; iter++){
        // Y_pred = X*W
        Matrix pred = multiply(X,W);
        // add bias
        for (int i = 0; i < pred.rows ; i++){
            pred.data[i] += b;
        }
        // difference = Pred-Y
        Matrix diff = subtract(pred, Y);
        //gradient = (X^T * diff)*(1/m)
        Matrix XT = transpose(X);
        Matrix grad1 = multiply(XT, diff);
        Matrix grad = scalar_multiply(grad1, (1.0/m));

        //update W=W-(alpha*grad)
        Matrix update = scalar_multiply(grad, alpha);
        Matrix W_updated = subtract(W, update);

        //gradient for bias
        double db = 0.0;
        for (int i = 0; i < diff.rows ; i++){
            db += diff.data[i];
        }
        db /= m;
        
        // update bias
        b -= (alpha*db);

        free(pred.data);
        free(diff.data);
        free(XT.data);
        free(grad1.data);
        free(grad.data);
        free(update.data);
        free(W.data);

        W = W_updated; 

        if (iter%100 == 0) printf("Iteration %d done\n", iter);
    }

    // free memory
    free(X.data);
    free(Y.data);

    // test
    Matrix X_test = load_csv("test_features.csv");
    apply_scaling(X_test, means, stds);
    Matrix predictions = multiply(X_test, W);
    for (int i = 0; i < predictions.rows; i++){
        predictions.data[i] += b;
        printf("Sample %d predicted value: %f\n", i, predictions.data[i]);
    }

    // MSE value
    Matrix Y_test = load_csv("test_labels.csv");

    double mse = 0.0;

    for (int i = 0; i < predictions.rows; i++) {
        double error = predictions.data[i] - Y_test.data[i];
        mse += error * error;
    }

    mse /= predictions.rows;

    printf("Mean Squared Error: %f\n", mse);

    free(Y_test.data);

    free(means);
    free(stds);
    free(W.data);
    free(X_test.data);
    free(predictions.data);

    return 0;
}