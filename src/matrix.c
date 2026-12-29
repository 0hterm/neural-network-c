#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include "matrix.h"

// Matrix
// [0,0,0,0,0,
//  0,0,0,0,0,
//  0,0,0,0,0],
// etc.

struct Matrix initialize_matrix(int rows, int cols){
    struct Matrix mx;
    int total_elements = rows * cols;

    mx.data = calloc(total_elements, sizeof(int));
    mx.cols = cols;
    mx.rows = rows;

    return mx;
};

int free_matrix(struct Matrix* mx) {
    free(mx->data);
    return 0;
};

int set_val(int val, int row, int col, struct Matrix *mx) {
    assert(mx);
    assert(mx->data);
    assert(row < mx->rows && row >= 0);
    assert(col < mx->cols && col >= 0);

    if (row > mx->rows - 1 || row < 0) {
        printf("Error: row index %d out of range 0 - %d", row, mx->rows);
        return -1;
    }

    if (col > mx->cols - 1 || col < 0) {
        printf("Error: col index %d out of range 0 - %d", col, mx->cols);
        return -1;
    }

    int row_trans = row * mx->cols;
    int index = row_trans + col;
    mx->data[index] = val;

    return 0;
};

int get_val(int row, int col, struct Matrix *mx) {
    /* TO-DO */
    return 0;
};
