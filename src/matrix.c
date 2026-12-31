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

    mx.data = calloc(total_elements, sizeof(*mx.data));
    if (!mx.data) {
        fprintf(stderr, "Matrix allocation failed.\n");
        return (struct Matrix){0};
    }

    mx.cols = cols;
    mx.rows = rows;

    return mx;
};

int free_matrix(struct Matrix* mx) {
    free(mx->data);
    mx->data = NULL;
    return 0;
};

static void validate(int row, int col, const struct Matrix *mx) {
    assert(mx);
    assert(mx->data);
    assert(row >= 0 && row < mx->rows);
    assert(col >= 0 && col < mx->cols);
};

int set_val(float val, int row, int col, struct Matrix *mx) {
    validate(row, col, mx);

    int row_trans = row * mx->cols;
    int index = row_trans + col;
    mx->data[index] = val;

    return EXIT_SUCCESS;
};

float get_val(int row, int col, const struct Matrix *mx) {
    validate(row, col, mx);

    int search_index = (row * mx->cols) + col;
    return mx->data[search_index];
};

struct Matrix add_matrix(const struct Matrix *mx1, const struct Matrix *mx2) {
    validate(0, 0, mx1);
    validate(0, 0, mx2);
    assert(mx1->rows == mx2->rows && mx1->cols == mx2->cols);

    struct Matrix result_mx = initialize_matrix(mx1->rows, mx1->cols);
    if (!result_mx.data) {
        fprintf(stderr, "Matrix allocation failed.\n");
        return (struct Matrix){0};
    }

    size_t total_n = (size_t)mx1->rows * mx1->cols;
    for (int i=0; i<total_n; i++) {
        result_mx.data[i] = mx1->data[i] + mx2->data[i];
    }

    return result_mx;
};

struct Matrix multiply_matrix(const struct Matrix *mx1, const struct Matrix *mx2) {
    assert(mx1->cols == mx2->rows);

    int rows = mx1->rows;
    int cols = mx2->cols;
    struct Matrix result_mx = initialize_matrix(rows, cols);
    if (!result_mx.data) {
        fprintf(stderr, "Matrix allocation failed.\n");
        return (struct Matrix){0};
    }

    // 3x2 * 2x4 = 3x4
    for (int i = 0; i < mx1->rows; ++i) {
        for (int j = 0; j < mx2->cols; ++j) {
            float sum = 0.0f;

            for (int k = 0; k < mx1->cols; ++k) {
                float a = mx1->data[i * mx1->cols + k];   // A[i, k]
                float b = mx2->data[k * mx2->cols + j];   // B[k, j]
                sum += a * b;
            }
            result_mx.data[i * result_mx.cols + j] = sum; // C[i, j]
        }
    }
    return result_mx;
};
