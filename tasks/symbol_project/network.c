#include "network.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#ifndef PI
#define PI 3.14159265358979323846
#endif

static double rand_uniform(void) {
    return ((double)rand() + 1.0) / ((double)RAND_MAX + 2.0);
}

static double rand_normal(void) {
    double u1 = rand_uniform();
    double u2 = rand_uniform();
    return sqrt(-2.0 * log(u1)) * cos(2.0 * PI * u2);
}

static double relu(double x) {
    return x > 0.0 ? x : 0.0;
}

static double relu_derivative(double x) {
    return x > 0.0 ? 1.0 : 0.0;
}

static int argmax(const double *arr, int n) {
    int best = 0;
    for (int i = 1; i < n; ++i) {
        if (arr[i] > arr[best]) {
            best = i;
        }
    }
    return best;
}

int network_init(Network *net, const int *sizes, int num_layers) {
    int l;
    if (!net || !sizes || num_layers < 2) {
        return 0;
    }

    memset(net, 0, sizeof(*net));
    net->num_layers = num_layers;
    net->sizes = (int *)malloc((size_t)num_layers * sizeof(int));
    net->W = (double **)calloc((size_t)(num_layers - 1), sizeof(double *));
    net->b = (double **)calloc((size_t)(num_layers - 1), sizeof(double *));
    net->a = (double **)calloc((size_t)num_layers, sizeof(double *));
    net->z = (double **)calloc((size_t)num_layers, sizeof(double *));
    net->delta = (double **)calloc((size_t)num_layers, sizeof(double *));

    if (!net->sizes || !net->W || !net->b || !net->a || !net->z || !net->delta) {
        network_free(net);
        return 0;
    }

    for (l = 0; l < num_layers; ++l) {
        net->sizes[l] = sizes[l];
        net->a[l] = (double *)calloc((size_t)sizes[l], sizeof(double));
        net->z[l] = (double *)calloc((size_t)sizes[l], sizeof(double));
        net->delta[l] = (double *)calloc((size_t)sizes[l], sizeof(double));
        if (!net->a[l] || !net->z[l] || !net->delta[l]) {
            network_free(net);
            return 0;
        }
    }

    for (l = 0; l < num_layers - 1; ++l) {
        int fan_in = sizes[l];
        int fan_out = sizes[l + 1];
        double scale = sqrt(2.0 / (double)fan_in);
        net->W[l] = (double *)malloc((size_t)fan_in * fan_out * sizeof(double));
        net->b[l] = (double *)calloc((size_t)fan_out, sizeof(double));
        if (!net->W[l] || !net->b[l]) {
            network_free(net);
            return 0;
        }

        for (int i = 0; i < fan_out; ++i) {
            for (int j = 0; j < fan_in; ++j) {
                net->W[l][(size_t)i * fan_in + j] = rand_normal() * scale;
            }
        }
    }

    return 1;
}

void network_free(Network *net) {
    if (!net) return;
    if (net->W) {
        for (int l = 0; l < net->num_layers - 1; ++l) {
            free(net->W[l]);
        }
    }
    if (net->b) {
        for (int l = 0; l < net->num_layers - 1; ++l) {
            free(net->b[l]);
        }
    }
    if (net->a) {
        for (int l = 0; l < net->num_layers; ++l) {
            free(net->a[l]);
        }
    }
    if (net->z) {
        for (int l = 0; l < net->num_layers; ++l) {
            free(net->z[l]);
        }
    }
    if (net->delta) {
        for (int l = 0; l < net->num_layers; ++l) {
            free(net->delta[l]);
        }
    }

    free(net->sizes);
    free(net->W);
    free(net->b);
    free(net->a);
    free(net->z);
    free(net->delta);
    memset(net, 0, sizeof(*net));
}

void network_forward(Network *net, const double *input) {
    int L = net->num_layers;
    int l;

    memcpy(net->a[0], input, (size_t)net->sizes[0] * sizeof(double));

    for (l = 1; l < L - 1; ++l) {
        int n_prev = net->sizes[l - 1];
        int n_curr = net->sizes[l];
        for (int i = 0; i < n_curr; ++i) {
            double sum = net->b[l - 1][i];
            for (int j = 0; j < n_prev; ++j) {
                sum += net->W[l - 1][(size_t)i * n_prev + j] * net->a[l - 1][j];
            }
            net->z[l][i] = sum;
            net->a[l][i] = relu(sum);
        }
    }

    {
        int out_layer = L - 1;
        int n_prev = net->sizes[out_layer - 1];
        int n_out = net->sizes[out_layer];
        double max_logit = -1e300;

        for (int i = 0; i < n_out; ++i) {
            double sum = net->b[out_layer - 1][i];
            for (int j = 0; j < n_prev; ++j) {
                sum += net->W[out_layer - 1][(size_t)i * n_prev + j] * net->a[out_layer - 1][j];
            }
            net->z[out_layer][i] = sum;
            if (sum > max_logit) {
                max_logit = sum;
            }
        }

        double denom = 0.0;
        for (int i = 0; i < n_out; ++i) {
            net->a[out_layer][i] = exp(net->z[out_layer][i] - max_logit);
            denom += net->a[out_layer][i];
        }
        for (int i = 0; i < n_out; ++i) {
            net->a[out_layer][i] /= denom;
        }
    }
}

int network_predict(const Network *net) {
    return argmax(net->a[net->num_layers - 1], net->sizes[net->num_layers - 1]);
}

double network_train_sample(Network *net, const double *input, int label,
                            double learning_rate, double lambda, int *predicted_before_update) {
    int L = net->num_layers;
    int out_layer = L - 1;
    int n_out = net->sizes[out_layer];
    double loss;

    network_forward(net, input);
    if (predicted_before_update) {
        *predicted_before_update = network_predict(net);
    }
    loss = -log(net->a[out_layer][label] + 1e-12);

    for (int i = 0; i < n_out; ++i) {
        double y = (i == label) ? 1.0 : 0.0;
        net->delta[out_layer][i] = net->a[out_layer][i] - y;
    }

    for (int l = out_layer - 1; l >= 1; --l) {
        int n_curr = net->sizes[l];
        int n_next = net->sizes[l + 1];
        for (int i = 0; i < n_curr; ++i) {
            double sum = 0.0;
            for (int j = 0; j < n_next; ++j) {
                sum += net->W[l][(size_t)j * n_curr + i] * net->delta[l + 1][j];
            }
            net->delta[l][i] = sum * relu_derivative(net->z[l][i]);
        }
    }

    for (int l = 0; l < L - 1; ++l) {
        int n_prev = net->sizes[l];
        int n_curr = net->sizes[l + 1];
        for (int i = 0; i < n_curr; ++i) {
            for (int j = 0; j < n_prev; ++j) {
                size_t idx = (size_t)i * n_prev + j;
                double grad = net->delta[l + 1][i] * net->a[l][j] + lambda * net->W[l][idx];
                net->W[l][idx] -= learning_rate * grad;
            }
            net->b[l][i] -= learning_rate * net->delta[l + 1][i];
        }
    }

    return loss;
}

Metrics network_evaluate(Network *net, const Dataset *ds) {
    Metrics m = {0.0, 0.0};
    int correct = 0;
    int out_layer = net->num_layers - 1;

    for (int i = 0; i < ds->num_samples; ++i) {
        const double *x = &ds->X[(size_t)i * ds->input_size];
        int y = ds->y[i];
        network_forward(net, x);
        m.loss += -log(net->a[out_layer][y] + 1e-12);
        if (network_predict(net) == y) {
            correct++;
        }
    }

    m.loss /= (double)ds->num_samples;
    m.accuracy = (double)correct / (double)ds->num_samples;
    return m;
}

void save_hidden_heatmap(Network *net, const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        fprintf(stderr, "Не удалось сохранить heatmap в %s\n", filename);
        return;
    }

    for (int l = 1; l < net->num_layers - 1; ++l) {
        fprintf(fp, "# layer %d size %d\n", l, net->sizes[l]);
        for (int i = 0; i < net->sizes[l]; ++i) {
            fprintf(fp, "%.6f", net->a[l][i]);
            if (i + 1 < net->sizes[l]) {
                fputc((i + 1) % 16 == 0 ? '\n' : ' ', fp);
            }
        }
        fputc('\n', fp);
        fputc('\n', fp);
    }
    fclose(fp);
}

void print_probabilities(Network *net, const double *input) {
    int out_layer = net->num_layers - 1;
    network_forward(net, input);
    printf("Вероятности классов:\n");
    for (int i = 0; i < net->sizes[out_layer]; ++i) {
        printf("  class %d -> %.6f\n", i, net->a[out_layer][i]);
    }
}
