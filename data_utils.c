// csv parser + 

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "matrix.h"


Matrix load_csv(char* filename){
    FILE *fp = fopen(filename, "r");

    if (fp == NULL){
    printf("File not found\n");
    exit(1);
    }

    char *line = NULL;
    size_t len = 0;
    ssize_t read;

    getline(&line, &len, fp); // skip header
    
    int rows = 0;
    int cols = 0;

    while ((read = getline(&line, &len, fp)) != -1) {
        if (rows == 0){
            char *tmp = strdup(line);
            char *token = strtok(tmp, ",");
            while(token){cols++; token = strtok(NULL, ",");}
            free(tmp);
        }
        rows++;
    }
    free(line);

    Matrix m;
    m.rows = rows;
    m.cols = cols;
    m.data = (double *)malloc(rows * cols * sizeof(double));

    // Reset and fill
    rewind(fp);
    line = NULL;
    len = 0;

    getline(&line, &len, fp);

    int r = 0;

    while ((read = getline(&line, &len, fp)) != -1){
        int c = 0;
        char *token = strtok(line, ",");
        while(token != NULL) {
            // Convert string to double and store in 1D flat array
            m.data[r * cols + c] = atof(token);
            c++;
            token = strtok(NULL, ",");
        }
        r++;
    }
    free(line);

    fclose(fp);
    return m;
}

