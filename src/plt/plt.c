#include "plt.h"
#include <math.h>

float max(float a, float b) { return a > b ? a : b; }
float min(float a, float b) { return a < b ? a : b; }

#define ESC "\x1b"
#define RES ESC "[0m"

float mod(float a, float b) {
    float full;
    float frac = modff(a, &full);

    return (int)full % (int)b + frac;
}

void plt_hist(float* data, size_t len, size_t rows, size_t cols) {
    // x-range
    float x_min = data[0], x_max = data[0];
    for (size_t i = 1 ; i < len ; ++i) {
        float val = data[i];

        if (x_min > val) x_min = val;
        if (x_max < val) x_max = val;
    }

    float x_range_inv = 1.0f / (x_max - x_min);

    // Keep track of bucket counts.
    size_t buckets[cols] = {};
    size_t bucket_max = 0;

    for (size_t i = 0; i < len; ++i) {
        size_t buc_ix = (data[i] - x_min) * x_range_inv * cols; // Normalizing
        buc_ix = buc_ix > cols - 1 ? cols - 1 : buc_ix;

        buckets[buc_ix]++;
        if (buckets[buc_ix] > bucket_max) {bucket_max = buckets[buc_ix];}
    }

    // PLOTTING

    char *blocks[] = {
        " ",
        "\u2581",
        "\u2582",
        "\u2583",
        "\u2584",
        "\u2585",
        "\u2586",
        "\u2587",
        "\u2588",
    };

    size_t sub_heights = sizeof(blocks) / sizeof(*blocks) - 1;

    // SCALING HEIGHTS
    for (size_t i = 0 ; i < cols ; ++i) {
        buckets[i] = (buckets[i] * rows * sub_heights) / bucket_max;
    }

    for (size_t row = 0 ; row < rows; ++row) {
        size_t height = (rows - 1 - row) * sub_heights;
        for (size_t col = 0 ; col < cols ; ++col) {
            int block_ix = buckets[col] - height;

            block_ix = block_ix < 0 ? 0 : block_ix;
            block_ix = block_ix > (int) sub_heights ? sub_heights : block_ix;

            printf("%s", blocks[block_ix]);
        }
        printf("\n");
    }
}

static inline float f(float h, float s, float l, float n) {
    float a = s * min(l, 1.0f-l);
    float k = mod((n + h / 30.0f), 12.0f);
    return l - a * max(-1.0f, min(k - 3.0f, min(9.0f - k, 1.0f)));
}

void hsl_to_rgb(int *r, int *g, int *b, float h, float s, float l) {
    *r = f(h, s, l, 0.0f) * 255;
    *g = f(h, s, l, 8.0f) * 255;
    *b = f(h, s, l, 4.0f) * 255;
}

void col_grad(int *r, int *g, int *b, float *val) {
    float h, s, l;

    h = 290.0f + *val * 100.0f; 
    s = 0.4f + 0.6f * *val * *val;
    l = 0.4f + 0.3f * *val;
 
    hsl_to_rgb(r, g, b, h, s, l);
}

void plt_mat(Mat m) {
    // x-range
    float x_min = m.data[0], x_max = m.data[0];
    for (size_t i = 1 ; i < m.rows * m.cols ; ++i) {
        float val = m.data[i];

        if (x_min > val) x_min = val;
        if (x_max < val) x_max = val;
    }
    
    float max_abs = -x_min > x_max ? -x_min : x_max;
    for (size_t i = 0 ; i < (m.rows + 1) / 2 ; ++i) {
        for (size_t j = 0 ; j < m.cols ; ++j) {
            size_t mat_row_fg = i * 2 + 0;
            size_t mat_row_bg = i * 2 + 1;

            int r = 0, g = 0, b = 0;

            // foreground (top half)
            float val_fg = m.data[mat_row_fg * m.cols + j] / max_abs;
            col_grad(&r, &g, &b, &val_fg);
            printf(ESC "[38;2;%d;%d;%dm", r, g, b);

            // background (bottom half)
            if (mat_row_bg < m.rows) {
                float val_bg = m.data[mat_row_bg * m.cols + j] / max_abs;
                col_grad(&r, &g, &b, &val_bg);
                printf(ESC "[48;2;%d;%d;%dm", r, g, b);
            }

            printf("\u2580");
        }
        printf("\n"RES);
    }
}
