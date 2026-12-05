#ifndef PLT_H
#define PLT_H

#include "mat/mat.h"
#include <stdio.h>
#include <stdlib.h>

void plt_hist(float* data, size_t len, size_t rows, size_t cols);

void plt_mat(Mat m);
#endif // PLT_H
