#ifndef MATRIX_H
#define MATRIX_H

struct Matrix {
    float* data;
    int cols;
    int rows;
};

struct Matrix initialize_matrix(int rows, int cols);

int free_matrix(struct Matrix* mx);

int set_val(float val, int row, int col, struct Matrix* mx);

float get_val(int row, int col, const struct Matrix* mx);

struct Matrix add_matrix(const struct Matrix* mx1, const struct Matrix* mx2);

struct Matrix multiply_matrix(const struct Matrix* mx1, const struct Matrix* mx2);

#endif
