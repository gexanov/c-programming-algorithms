#ifndef DATASET_H
#define DATASET_H

typedef struct {
    int num_samples;
    int input_size;
    int num_classes;
    double *X;
    unsigned char *y;
} Dataset;

int dataset_init(Dataset *ds, int num_samples, int input_size, int num_classes);
void dataset_free(Dataset *ds);
void dataset_shuffle(Dataset *ds);
int generate_synthetic_digits(Dataset *train, Dataset *test,
                              int train_per_class, int test_per_class,
                              int input_size, int num_classes);
int load_mnist_csv(const char *filename, Dataset *ds, int input_size, int num_classes);
void add_input_noise(double *x, int n, double ratio, double amplitude);

#endif
