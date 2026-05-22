#ifndef CONFIG_H
#define CONFIG_H

#include <stddef.h>

#define MAX_LAYERS 32
#define MAX_LINE_LENGTH 1024

typedef struct {
    int num_layers;
    int *layers;
    double learning_rate;
    double regularization;
    int epochs;
    double noise_ratio;
    double noise_amplitude;
    int seed;
    int train_samples_per_class;
    int test_samples_per_class;
    int print_every;
} Config;

int load_config(const char *filename, Config *cfg);
void free_config(Config *cfg);
void print_config(const Config *cfg);

#endif
