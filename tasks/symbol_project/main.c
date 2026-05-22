#include "config.h"
#include "dataset.h"
#include "network.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static void copy_sample(double *dst, const double *src, int n) {
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
}

static void write_loss_header(FILE *fp) {
    if (fp) {
        fprintf(fp, "epoch train_loss train_accuracy test_loss test_accuracy\n");
    }
}

static void shuffle_indices(int *idx, int n) {
    for (int i = n - 1; i > 0; --i) {
        int j = rand() % (i + 1);
        int tmp = idx[i];
        idx[i] = idx[j];
        idx[j] = tmp;
    }
}

int main(int argc, char **argv) {
    Config cfg;
    Dataset train = {0};
    Dataset test = {0};
    Network net;
    FILE *loss_fp = NULL;
    const char *config_path = "config.txt";
    int use_csv = 0;

    if (argc >= 2) {
        config_path = argv[1];
    }
    if (argc == 4) {
        use_csv = 1;
    } else if (argc != 1 && argc != 2) {
        fprintf(stderr, "Использование:\n");
        fprintf(stderr, "  %s [config.txt]\n", argv[0]);
        fprintf(stderr, "  %s [config.txt] train.csv test.csv\n", argv[0]);
        return 1;
    }

    if (!load_config(config_path, &cfg)) {
        return 1;
    }

    srand((unsigned int)cfg.seed);
    print_config(&cfg);

    if (use_csv) {
        if (!load_mnist_csv(argv[2], &train, cfg.layers[0], cfg.layers[cfg.num_layers - 1]) ||
            !load_mnist_csv(argv[3], &test, cfg.layers[0], cfg.layers[cfg.num_layers - 1])) {
            free_config(&cfg);
            dataset_free(&train);
            dataset_free(&test);
            return 1;
        }
        printf("Загружен CSV-датасет: train=%d, test=%d\n", train.num_samples, test.num_samples);
    } else {
        if (!generate_synthetic_digits(&train, &test,
                                       cfg.train_samples_per_class,
                                       cfg.test_samples_per_class,
                                       cfg.layers[0],
                                       cfg.layers[cfg.num_layers - 1])) {
            free_config(&cfg);
            return 1;
        }
        printf("Сгенерирован синтетический датасет: train=%d, test=%d\n", train.num_samples, test.num_samples);
    }

    if (!network_init(&net, cfg.layers, cfg.num_layers)) {
        fprintf(stderr, "Не удалось инициализировать сеть.\n");
        free_config(&cfg);
        dataset_free(&train);
        dataset_free(&test);
        return 1;
    }

    loss_fp = fopen("loss.txt", "w");
    write_loss_header(loss_fp);

    printf("\nСтарт обучения...\n");
    int *order = (int *)malloc((size_t)train.num_samples * sizeof(int));
    double *noisy = (double *)malloc((size_t)train.input_size * sizeof(double));
    if (!order || !noisy) {
        fprintf(stderr, "Ошибка выделения памяти под рабочие буферы обучения.\n");
        free(order);
        free(noisy);
        if (loss_fp) fclose(loss_fp);
        network_free(&net);
        dataset_free(&train);
        dataset_free(&test);
        free_config(&cfg);
        return 1;
    }
    for (int i = 0; i < train.num_samples; ++i) {
        order[i] = i;
    }

    for (int epoch = 1; epoch <= cfg.epochs; ++epoch) {
        double epoch_loss = 0.0;
        int correct = 0;

        shuffle_indices(order, train.num_samples);
        for (int p = 0; p < train.num_samples; ++p) {
            int i = order[p];
            const double *x = &train.X[(size_t)i * train.input_size];
            int y = train.y[i];
            int pred = -1;
            copy_sample(noisy, x, train.input_size);
            add_input_noise(noisy, train.input_size, cfg.noise_ratio, cfg.noise_amplitude);
            double loss = network_train_sample(&net, noisy, y, cfg.learning_rate, cfg.regularization, &pred);
            if (pred == y) {
                correct++;
            }
            epoch_loss += loss;
        }

        epoch_loss /= (double)train.num_samples;
        double train_acc = (double)correct / (double)train.num_samples;

        if (epoch % cfg.print_every == 0 || epoch == 1 || epoch == cfg.epochs) {
            Metrics test_metrics = network_evaluate(&net, &test);
            printf("epoch %4d | train_loss=%.6f | train_acc=%.4f | test_loss=%.6f | test_acc=%.4f\n",
                   epoch, epoch_loss, train_acc, test_metrics.loss, test_metrics.accuracy);
            if (loss_fp) {
                fprintf(loss_fp, "%d %.8f %.8f %.8f %.8f\n",
                        epoch, epoch_loss, train_acc, test_metrics.loss, test_metrics.accuracy);
                fflush(loss_fp);
            }
        }
    }
    free(order);
    free(noisy);

    if (loss_fp) {
        fclose(loss_fp);
    }

    printf("\nПрогнозы для первых 5 тестовых объектов:\n");
    for (int i = 0; i < 5 && i < test.num_samples; ++i) {
        printf("\nОбъект %d, true_label=%d\n", i, test.y[i]);
        print_probabilities(&net, &test.X[(size_t)i * test.input_size]);
    }

    network_forward(&net, &test.X[0]);
    save_hidden_heatmap(&net, "heatmap.txt");
    printf("\nФайл heatmap.txt сохранён.\n");
    printf("Файл loss.txt сохранён.\n");

    network_free(&net);
    dataset_free(&train);
    dataset_free(&test);
    free_config(&cfg);
    return 0;
}
