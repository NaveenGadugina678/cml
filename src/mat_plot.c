#include "rng/rng.h"
#include "mat/mat.h"
#include "plt/plt.h"
#include <math.h>

// claude gen fun
static float seg_dist(float px, float py, float ax, float ay, float bx, float by) {
    float dx = bx - ax, dy = by - ay;
    float t = ((px - ax) * dx + (py - ay) * dy) / (dx * dx + dy * dy);
    t = t < 0 ? 0 : (t > 1 ? 1 : t);
    float cx = ax + t * dx - px, cy = ay + t * dy - py;
    return sqrtf(cx * cx + cy * cy);
}

// claude gen fun
static void mat_five(Mat a) {
    static const float P[][2] = {
        {22, 5}, {10, 5}, {9, 15}, {15, 13}, {21, 15}, {23, 20}, {21, 26}, {15, 28}, {8, 26}
    };
    size_t n = sizeof P / sizeof P[0];
    for (size_t i = 0; i < a.rows; ++i)
        for (size_t j = 0; j < a.cols; ++j) {
            float d = 1e9f;
            for (size_t k = 0; k + 1 < n; ++k) {
                float s = seg_dist((float)j, (float)i, P[k][0], P[k][1], P[k+1][0], P[k+1][1]);
                if (s < d) d = s;
            }
            float v = expf(-(d * d) / (2.0f * 1.3f * 1.3f));
            a.data[i * a.cols + j] = v > 1.0f ? 1.0f : v;
        }
}

int main(void) {

    Mat a = {.rows = 32, .cols = 32, .data = (float[32 * 32]) {}};
    // for (size_t i = 0 ; i < a.rows ; ++i) {
    //     for (size_t j = 0 ; j < a.cols ; ++j) {
    //
    //         float x = ((float) j / a.cols - 0.05f) * 0.4f;
    //         float y = ((float) i / a.rows - 0.05f) * 0.2f;
    //         a.data[i * a.cols + j] = x * x + y * y;
    //         a.data[i * a.cols + j] += cosf(x * 0.3f);
    //         a.data[i * a.cols + j] += cosf(y * 0.2f); 
    //     }
    // }

    // mat_gen(a, rng_norm);
    mat_five(a);
    plt_mat(a);

    return 0;
}
