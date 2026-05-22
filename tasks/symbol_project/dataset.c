#include "dataset.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <ctype.h>

#define IMG_W 28
#define IMG_H 28
#define CSV_BUFFER_SIZE 32768

static double rand_uniform(void) {
    return (double)rand() / (double)RAND_MAX;
}

static int rand_int(int low, int high) {
    if (high <= low) {
        return low;
    }
    return low + rand() % (high - low + 1);
}

static double clamp01(double v) {
    if (v < 0.0) return 0.0;
    if (v > 1.0) return 1.0;
    return v;
}

int dataset_init(Dataset *ds, int num_samples, int input_size, int num_classes) {
    if (!ds || num_samples <= 0 || input_size <= 0 || num_classes <= 0) {
        return 0;
    }

    ds->num_samples = num_samples;
    ds->input_size = input_size;
    ds->num_classes = num_classes;
    ds->X = (double *)calloc((size_t)num_samples * (size_t)input_size, sizeof(double));
    ds->y = (unsigned char *)calloc((size_t)num_samples, sizeof(unsigned char));

    if (!ds->X || !ds->y) {
        dataset_free(ds);
        return 0;
    }
    return 1;
}

void dataset_free(Dataset *ds) {
    if (!ds) return;
    free(ds->X);
    free(ds->y);
    ds->X = NULL;
    ds->y = NULL;
    ds->num_samples = 0;
    ds->input_size = 0;
    ds->num_classes = 0;
}

void dataset_shuffle(Dataset *ds) {
    int i;
    if (!ds || !ds->X || !ds->y) return;

    for (i = ds->num_samples - 1; i > 0; --i) {
        int j = rand() % (i + 1);
        if (j != i) {
            int k;
            unsigned char tmp_y = ds->y[i];
            ds->y[i] = ds->y[j];
            ds->y[j] = tmp_y;
            for (k = 0; k < ds->input_size; ++k) {
                double tmp = ds->X[(size_t)i * ds->input_size + k];
                ds->X[(size_t)i * ds->input_size + k] = ds->X[(size_t)j * ds->input_size + k];
                ds->X[(size_t)j * ds->input_size + k] = tmp;
            }
        }
    }
}

static void clear_image(double *img) {
    int i;
    for (i = 0; i < IMG_W * IMG_H; ++i) {
        img[i] = 0.0;
    }
}

static void set_pixel(double *img, int x, int y, double value) {
    if (x >= 0 && x < IMG_W && y >= 0 && y < IMG_H) {
        int idx = y * IMG_W + x;
        if (value > img[idx]) {
            img[idx] = value;
        }
    }
}

static void draw_hline(double *img, int x0, int x1, int y, int t, double value) {
    int x, dy;
    if (x0 > x1) {
        int tmp = x0; x0 = x1; x1 = tmp;
    }
    for (x = x0; x <= x1; ++x) {
        for (dy = -t; dy <= t; ++dy) {
            set_pixel(img, x, y + dy, value);
        }
    }
}

static void draw_vline(double *img, int x, int y0, int y1, int t, double value) {
    int y, dx;
    if (y0 > y1) {
        int tmp = y0; y0 = y1; y1 = tmp;
    }
    for (y = y0; y <= y1; ++y) {
        for (dx = -t; dx <= t; ++dx) {
            set_pixel(img, x + dx, y, value);
        }
    }
}

static void draw_diag(double *img, int x0, int y0, int x1, int y1, int t, double value) {
    int steps = abs(x1 - x0);
    if (abs(y1 - y0) > steps) steps = abs(y1 - y0);
    if (steps == 0) steps = 1;
    for (int s = 0; s <= steps; ++s) {
        double alpha = (double)s / (double)steps;
        int x = (int)round((1.0 - alpha) * x0 + alpha * x1);
        int y = (int)round((1.0 - alpha) * y0 + alpha * y1);
        for (int dx = -t; dx <= t; ++dx) {
            for (int dy = -t; dy <= t; ++dy) {
                set_pixel(img, x + dx, y + dy, value);
            }
        }
    }
}

static void box_blur(double *img) {
    double tmp[IMG_W * IMG_H];
    int x, y, dx, dy;
    for (y = 0; y < IMG_H; ++y) {
        for (x = 0; x < IMG_W; ++x) {
            double sum = 0.0;
            int cnt = 0;
            for (dy = -1; dy <= 1; ++dy) {
                for (dx = -1; dx <= 1; ++dx) {
                    int xx = x + dx;
                    int yy = y + dy;
                    if (xx >= 0 && xx < IMG_W && yy >= 0 && yy < IMG_H) {
                        sum += img[yy * IMG_W + xx];
                        cnt++;
                    }
                }
            }
            tmp[y * IMG_W + x] = sum / (double)cnt;
        }
    }
    memcpy(img, tmp, sizeof(tmp));
}

static void shift_image(const double *src, double *dst, int sx, int sy) {
    int x, y;
    clear_image(dst);
    for (y = 0; y < IMG_H; ++y) {
        for (x = 0; x < IMG_W; ++x) {
            int xx = x - sx;
            int yy = y - sy;
            if (xx >= 0 && xx < IMG_W && yy >= 0 && yy < IMG_H) {
                dst[y * IMG_W + x] = src[yy * IMG_W + xx];
            }
        }
    }
}

static void draw_seven_segment_digit(double *img, int digit, int thickness, double intensity) {
    const int A = 1 << 0;
    const int B = 1 << 1;
    const int C = 1 << 2;
    const int D = 1 << 3;
    const int E = 1 << 4;
    const int F = 1 << 5;
    const int G = 1 << 6;
    static const int masks[10] = {
        A | B | C | D | E | F,
        B | C,
        A | B | G | E | D,
        A | B | G | C | D,
        F | G | B | C,
        A | F | G | C | D,
        A | F | G | E | C | D,
        A | B | C,
        A | B | C | D | E | F | G,
        A | B | C | D | F | G
    };

    int mask = masks[digit];
    int left = 5;
    int right = 22;
    int top = 4;
    int mid = 13;
    int bottom = 23;
    int upper_y0 = 6;
    int upper_y1 = 11;
    int lower_y0 = 15;
    int lower_y1 = 21;

    clear_image(img);

    if (mask & A) draw_hline(img, left, right, top, thickness, intensity);
    if (mask & B) draw_vline(img, right, upper_y0, upper_y1, thickness, intensity);
    if (mask & C) draw_vline(img, right, lower_y0, lower_y1, thickness, intensity);
    if (mask & D) draw_hline(img, left, right, bottom, thickness, intensity);
    if (mask & E) draw_vline(img, left, lower_y0, lower_y1, thickness, intensity);
    if (mask & F) draw_vline(img, left, upper_y0, upper_y1, thickness, intensity);
    if (mask & G) draw_hline(img, left, right, mid, thickness, intensity);

    if (digit == 0) {
        draw_diag(img, left + 1, upper_y0, left + 1, lower_y1, 0, intensity * 0.2);
        draw_diag(img, right - 1, upper_y0, right - 1, lower_y1, 0, intensity * 0.2);
    } else if (digit == 2) {
        draw_diag(img, right - 1, upper_y1, left + 1, lower_y0, thickness > 1 ? 1 : 0, intensity * 0.5);
    } else if (digit == 4) {
        draw_vline(img, 14, upper_y0, lower_y0, 0, intensity * 0.4);
    } else if (digit == 7) {
        draw_diag(img, right, upper_y0, 10, bottom, thickness > 1 ? 1 : 0, intensity * 0.8);
    }
}

static void distort_image(double *img) {
    int k;
    for (k = 0; k < 10; ++k) {
        int x = rand_int(0, IMG_W - 1);
        int y = rand_int(0, IMG_H - 1);
        img[y * IMG_W + x] = clamp01(img[y * IMG_W + x] + (rand_uniform() - 0.5) * 0.25);
    }
    box_blur(img);
}

static void build_digit_sample(int digit, double *out) {
    double base[IMG_W * IMG_H];
    double shifted[IMG_W * IMG_H];
    int thickness = rand_int(1, 2);
    double intensity = 0.75 + rand_uniform() * 0.25;
    int sx = rand_int(-2, 2);
    int sy = rand_int(-2, 2);

    draw_seven_segment_digit(base, digit, thickness, intensity);
    shift_image(base, shifted, sx, sy);
    distort_image(shifted);

    for (int i = 0; i < IMG_W * IMG_H; ++i) {
        out[i] = clamp01(shifted[i]);
    }
}

int generate_synthetic_digits(Dataset *train, Dataset *test,
                              int train_per_class, int test_per_class,
                              int input_size, int num_classes) {
    int total_train, total_test;
    int digit, sample;

    if (input_size != IMG_W * IMG_H) {
        fprintf(stderr, "Синтетический генератор ожидает размер входа 784 (28x28).\n");
        return 0;
    }
    if (num_classes != 10) {
        fprintf(stderr, "Синтетический генератор сейчас поддерживает только 10 классов (цифры 0-9).\n");
        return 0;
    }

    total_train = train_per_class * num_classes;
    total_test = test_per_class * num_classes;

    if (!dataset_init(train, total_train, input_size, num_classes)) {
        return 0;
    }
    if (!dataset_init(test, total_test, input_size, num_classes)) {
        dataset_free(train);
        return 0;
    }

    for (digit = 0; digit < num_classes; ++digit) {
        for (sample = 0; sample < train_per_class; ++sample) {
            int idx = digit * train_per_class + sample;
            train->y[idx] = (unsigned char)digit;
            build_digit_sample(digit, &train->X[(size_t)idx * input_size]);
        }
        for (sample = 0; sample < test_per_class; ++sample) {
            int idx = digit * test_per_class + sample;
            test->y[idx] = (unsigned char)digit;
            build_digit_sample(digit, &test->X[(size_t)idx * input_size]);
        }
    }

    dataset_shuffle(train);
    dataset_shuffle(test);
    return 1;
}

void add_input_noise(double *x, int n, double ratio, double amplitude) {
    int i;
    if (!x || n <= 0) return;
    for (i = 0; i < n; ++i) {
        if (rand_uniform() < ratio) {
            double sign = (rand_uniform() < 0.5) ? -1.0 : 1.0;
            x[i] = clamp01(x[i] + sign * amplitude);
        }
    }
}

int load_mnist_csv(const char *filename, Dataset *ds, int input_size, int num_classes) {
    FILE *fp = fopen(filename, "r");
    char *line;
    int capacity = 1024;
    int count = 0;

    if (!fp) {
        fprintf(stderr, "Не удалось открыть CSV-файл: %s\n", filename);
        return 0;
    }

    line = (char *)malloc(CSV_BUFFER_SIZE);
    if (!line) {
        fclose(fp);
        return 0;
    }

    ds->num_samples = 0;
    ds->input_size = input_size;
    ds->num_classes = num_classes;
    ds->X = (double *)malloc((size_t)capacity * input_size * sizeof(double));
    ds->y = (unsigned char *)malloc((size_t)capacity * sizeof(unsigned char));
    if (!ds->X || !ds->y) {
        free(line);
        fclose(fp);
        dataset_free(ds);
        return 0;
    }

    while (fgets(line, CSV_BUFFER_SIZE, fp)) {
        char *token;
        int column = 0;
        int label = -1;

        if (!isdigit((unsigned char)line[0]) && line[0] != '-') {
            continue;
        }

        if (count >= capacity) {
            int new_capacity = capacity * 2;
            double *new_X = (double *)realloc(ds->X, (size_t)new_capacity * input_size * sizeof(double));
            unsigned char *new_y = (unsigned char *)realloc(ds->y, (size_t)new_capacity * sizeof(unsigned char));
            if (!new_X || !new_y) {
                free(new_X);
                free(new_y);
                free(line);
                fclose(fp);
                dataset_free(ds);
                return 0;
            }
            ds->X = new_X;
            ds->y = new_y;
            capacity = new_capacity;
        }

        token = strtok(line, ",");
        while (token) {
            if (column == 0) {
                label = atoi(token);
            } else if (column <= input_size) {
                ds->X[(size_t)count * input_size + (column - 1)] = atof(token) / 255.0;
            }
            column++;
            token = strtok(NULL, ",");
        }

        if (column == input_size + 1 && label >= 0 && label < num_classes) {
            ds->y[count] = (unsigned char)label;
            count++;
        }
    }

    free(line);
    fclose(fp);

    ds->num_samples = count;
    if (count == 0) {
        dataset_free(ds);
        fprintf(stderr, "CSV не содержит корректных записей.\n");
        return 0;
    }

    return 1;
}
