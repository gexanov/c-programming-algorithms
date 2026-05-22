#ifndef NETWORK_H
#define NETWORK_H

#include "dataset.h"

typedef struct {
    int num_layers;
    int *sizes;
    double **W;
    double **b;
    double **a;
    double **z;
    double **delta;
} Network;

typedef struct {
    double loss;
    double accuracy;
} Metrics;

int network_init(Network *net, const int *sizes, int num_layers);
void network_free(Network *net);
void network_forward(Network *net, const double *input);
int network_predict(const Network *net);
double network_train_sample(Network *net, const double *input, int label,
                            double learning_rate, double lambda, int *predicted_before_update);
Metrics network_evaluate(Network *net, const Dataset *ds);
void save_hidden_heatmap(Network *net, const char *filename);
void print_probabilities(Network *net, const double *input);

#endif
