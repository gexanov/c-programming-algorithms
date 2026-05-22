#include "config.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

static void trim(char *s) {
    char *start = s;
    while (*start && isspace((unsigned char)*start)) {
        start++;
    }
    if (start != s) {
        memmove(s, start, strlen(start) + 1);
    }

    size_t len = strlen(s);
    while (len > 0 && isspace((unsigned char)s[len - 1])) {
        s[len - 1] = '\0';
        len--;
    }
}

static int parse_layers(const char *value, int **layers_out, int *num_layers_out) {
    char buffer[MAX_LINE_LENGTH];
    char *token;
    int *layers = NULL;
    int count = 0;

    if (strlen(value) >= sizeof(buffer)) {
        return 0;
    }

    strcpy(buffer, value);
    token = strtok(buffer, ",");
    while (token != NULL) {
        trim(token);
        int neurons = atoi(token);
        if (neurons <= 0) {
            free(layers);
            return 0;
        }
        int *tmp = (int *)realloc(layers, (size_t)(count + 1) * sizeof(int));
        if (!tmp) {
            free(layers);
            return 0;
        }
        layers = tmp;
        layers[count++] = neurons;
        token = strtok(NULL, ",");
    }

    if (count < 2 || count > MAX_LAYERS) {
        free(layers);
        return 0;
    }

    *layers_out = layers;
    *num_layers_out = count;
    return 1;
}

int load_config(const char *filename, Config *cfg) {
    FILE *fp = fopen(filename, "r");
    char line[MAX_LINE_LENGTH];

    if (!cfg) {
        return 0;
    }

    cfg->num_layers = 0;
    cfg->layers = NULL;
    cfg->learning_rate = 0.01;
    cfg->regularization = 0.0001;
    cfg->epochs = 50;
    cfg->noise_ratio = 0.08;
    cfg->noise_amplitude = 0.2;
    cfg->seed = 42;
    cfg->train_samples_per_class = 120;
    cfg->test_samples_per_class = 30;
    cfg->print_every = 10;

    if (!fp) {
        fprintf(stderr, "Не удалось открыть конфигурационный файл: %s\n", filename);
        return 0;
    }

    while (fgets(line, sizeof(line), fp)) {
        char *colon;
        trim(line);

        if (line[0] == '\0' || line[0] == '#') {
            continue;
        }

        colon = strchr(line, ':');
        if (!colon) {
            continue;
        }

        *colon = '\0';
        char *key = line;
        char *value = colon + 1;
        trim(key);
        trim(value);

        if (strcmp(key, "neurons") == 0) {
            free(cfg->layers);
            cfg->layers = NULL;
            cfg->num_layers = 0;
            if (!parse_layers(value, &cfg->layers, &cfg->num_layers)) {
                fclose(fp);
                fprintf(stderr, "Ошибка парсинга строки neurons.\n");
                return 0;
            }
        } else if (strcmp(key, "learning_rate") == 0) {
            cfg->learning_rate = atof(value);
        } else if (strcmp(key, "regularization") == 0) {
            cfg->regularization = atof(value);
        } else if (strcmp(key, "epochs") == 0) {
            cfg->epochs = atoi(value);
        } else if (strcmp(key, "noise_ratio") == 0) {
            cfg->noise_ratio = atof(value);
        } else if (strcmp(key, "noise_amplitude") == 0) {
            cfg->noise_amplitude = atof(value);
        } else if (strcmp(key, "seed") == 0) {
            cfg->seed = atoi(value);
        } else if (strcmp(key, "train_samples_per_class") == 0) {
            cfg->train_samples_per_class = atoi(value);
        } else if (strcmp(key, "test_samples_per_class") == 0) {
            cfg->test_samples_per_class = atoi(value);
        } else if (strcmp(key, "print_every") == 0) {
            cfg->print_every = atoi(value);
        }
    }

    fclose(fp);

    if (cfg->num_layers < 2 || cfg->layers == NULL) {
        fprintf(stderr, "В конфиге не задана корректная архитектура neurons.\n");
        return 0;
    }

    if (cfg->learning_rate <= 0.0 || cfg->epochs <= 0 || cfg->print_every <= 0) {
        fprintf(stderr, "Некорректные числовые параметры конфигурации.\n");
        return 0;
    }

    return 1;
}

void free_config(Config *cfg) {
    if (!cfg) {
        return;
    }
    free(cfg->layers);
    cfg->layers = NULL;
    cfg->num_layers = 0;
}

void print_config(const Config *cfg) {
    int i;
    if (!cfg) {
        return;
    }
    printf("Конфигурация сети:\n");
    printf("  layers: ");
    for (i = 0; i < cfg->num_layers; ++i) {
        printf("%d", cfg->layers[i]);
        if (i + 1 < cfg->num_layers) {
            printf(" -> ");
        }
    }
    printf("\n");
    printf("  learning_rate: %.6f\n", cfg->learning_rate);
    printf("  regularization: %.6f\n", cfg->regularization);
    printf("  epochs: %d\n", cfg->epochs);
    printf("  noise_ratio: %.4f\n", cfg->noise_ratio);
    printf("  noise_amplitude: %.4f\n", cfg->noise_amplitude);
    printf("  seed: %d\n", cfg->seed);
    printf("  train_samples_per_class: %d\n", cfg->train_samples_per_class);
    printf("  test_samples_per_class: %d\n", cfg->test_samples_per_class);
    printf("  print_every: %d\n", cfg->print_every);
}
