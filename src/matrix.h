#ifndef MATRIX_H
#define MATRIX_H

struct Matrix {
    int* data;
    int cols;
    int rows;
};

struct Matrix initialize_matrix(int rows, int cols);

int free_matrix(struct Matrix* mx);

int set_val(int val, int row, int col, struct Matrix* mx);

int get_val(int row, int col, struct Matrix* mx);

#endif
