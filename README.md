# Linear Regression from Scratch in C

Implemented multivariate linear regression from scratch in C without using any external machine learning libraries.

## Features

- Custom CSV parser in C
- Matrix operations implemented from scratch:
  - multiplication
  - transpose
  - subtraction
  - scalar multiplication
- Feature standardization (mean normalization + standard deviation scaling)
- Batch gradient descent optimization
- Explicit bias term support
- Mean Squared Error (MSE) evaluation
- Works with numeric datasets

## Dataset

Tested on the Diabetes Regression Dataset from scikit-learn:  
https://www.kaggle.com/datasets/antoniofurioso/diabetes-dataset-sklearn

## Result

Mean Squared Error (MSE): ~2884.92

## Build

```bash
gcc main.c math.c data_utils.c -o diabetes_model -lm
```

## Run

Download the dataset linked above, split it into:

- `train_features.csv` (training features)
- `train_labels.csv` (training labels)
- `test_features.csv` (test features)
- `test_labels.csv` (test labels)

Then run:

```bash
./diabetes_model
```

## Future Improvements

- Support categorical feature encoding
- Add train/test split inside code
- Add mini-batch / stochastic gradient descent (SGD)
- Add model save/load support
- Add logistic regression extension