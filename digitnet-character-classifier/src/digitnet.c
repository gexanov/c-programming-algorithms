#ifdef _MSC_VER
#define _CRT_SECURE_NO_WARNINGS
#endif

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define INPUT_SIZE 784
#define IMAGE_SIDE 28
#define MAX_PATH_LEN 512
#define LINE_LEN 16384
#define MODEL_MAGIC "DIGITNET_TEXT_V1"

typedef struct
{
    int layer_count;
    int *sizes;
    double learning_rate;
    double regularization;
    double noise_probability;
    double noise_delta;
    int epochs;
    int train_limit;
    int test_limit;
    unsigned int seed;
    char train_images[MAX_PATH_LEN];
    char train_labels[MAX_PATH_LEN];
    char test_images[MAX_PATH_LEN];
    char test_labels[MAX_PATH_LEN];
    char model_path[MAX_PATH_LEN];
    char heatmap_path[MAX_PATH_LEN];
    char loss_path[MAX_PATH_LEN];
    char class_names_path[MAX_PATH_LEN];
    int transpose_images;
    int label_offset;
} Config;

typedef struct
{
    int count;
    int rows;
    int cols;
    unsigned char *pixels;
    unsigned char *labels;
} MnistData;

typedef struct
{
    int layer_count;
    int *sizes;
    double **weights;
    double **biases;
    double **activations;
    double **z_values;
    double **deltas;
} Network;

typedef struct
{
    int width;
    int height;
    unsigned char *pixels;
} Bitmap;

typedef struct
{
    int count;
    int capacity;
    double *epoch;
    double *train_loss;
    double *train_accuracy;
    double *validation_loss;
    double *validation_accuracy;
} LossHistory;

typedef struct
{
    int count;
    char **names;
} ClassNames;

static void die(const char *message)
{
    fprintf(stderr, "error: %s\n", message);
    exit(1);
}

static void *xcalloc(size_t count, size_t size)
{
    void *ptr = calloc(count, size);
    if (!ptr) die("out of memory");
    return ptr;
}

static void *xmalloc(size_t size)
{
    void *ptr = malloc(size);
    if (!ptr) die("out of memory");
    return ptr;
}

static int c_isspace(int c)
{
    return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f' || c == '\v';
}

static int c_toupper(int c)
{
    if (c >= 'a' && c <= 'z') return c - 'a' + 'A';
    return c;
}

static int c_tolower(int c)
{
    if (c >= 'A' && c <= 'Z') return c - 'A' + 'a';
    return c;
}

static size_t c_strlen(const char *s)
{
    size_t n = 0;
    while (s[n] != '\0') n++;
    return n;
}

static int c_strcmp(const char *a, const char *b)
{
    while (*a && *a == *b)
    {
        a++;
        b++;
    }
    return (unsigned char)*a - (unsigned char)*b;
}

static char *c_strchr(const char *s, int ch)
{
    char target = (char)ch;
    while (*s)
    {
        if (*s == target) return (char *)s;
        s++;
    }
    return target == '\0' ? (char *)s : NULL;
}

static void *c_memcpy(void *dst, const void *src, size_t n)
{
    unsigned char *d = (unsigned char *)dst;
    const unsigned char *s = (const unsigned char *)src;
    size_t i;
    for (i = 0; i < n; i++) d[i] = s[i];
    return dst;
}

static void *c_memset(void *dst, int value, size_t n)
{
    unsigned char *d = (unsigned char *)dst;
    size_t i;
    for (i = 0; i < n; i++) d[i] = (unsigned char)value;
    return dst;
}

static char *trim(char *s)
{
    char *end;
    while (*s && c_isspace((unsigned char)*s)) s++;
    if (*s == '\0') return s;
    end = s + c_strlen(s) - 1;
    while (end > s && c_isspace((unsigned char)*end))
    {
        *end = '\0';
        end--;
    }
    return s;
}

static void copy_string(char *dst, const char *src, size_t size)
{
    size_t i = 0;
    if (size == 0) return;
    while (i + 1 < size && src[i] != '\0')
    {
        dst[i] = src[i];
        i++;
    }
    dst[i] = '\0';
}

static double rand_unit(void)
{
    return (double)rand() / (double)RAND_MAX;
}

static double clamp01(double x)
{
    if (x < 0.0) return 0.0;
    if (x > 1.0) return 1.0;
    return x;
}

static void config_defaults(Config *cfg)
{
    cfg->layer_count = 3;
    cfg->sizes = (int *)xcalloc((size_t)cfg->layer_count, sizeof(int));
    cfg->sizes[0] = INPUT_SIZE;
    cfg->sizes[1] = 64;
    cfg->sizes[2] = 10;
    cfg->learning_rate = 0.01;
    cfg->regularization = 0.0001;
    cfg->noise_probability = 0.07;
    cfg->noise_delta = 0.2;
    cfg->epochs = 10;
    cfg->train_limit = 0;
    cfg->test_limit = 0;
    cfg->seed = 42u;
    copy_string(cfg->train_images, "data/train-images.idx3-ubyte", sizeof(cfg->train_images));
    copy_string(cfg->train_labels, "data/train-labels.idx1-ubyte", sizeof(cfg->train_labels));
    copy_string(cfg->test_images, "data/t10k-images.idx3-ubyte", sizeof(cfg->test_images));
    copy_string(cfg->test_labels, "data/t10k-labels.idx1-ubyte", sizeof(cfg->test_labels));
    copy_string(cfg->model_path, "model.txt", sizeof(cfg->model_path));
    copy_string(cfg->heatmap_path, "heatmap.txt", sizeof(cfg->heatmap_path));
    copy_string(cfg->loss_path, "loss.txt", sizeof(cfg->loss_path));
    copy_string(cfg->class_names_path, "", sizeof(cfg->class_names_path));
    cfg->transpose_images = 0;
    cfg->label_offset = 0;
}

static void config_free(Config *cfg)
{
    free(cfg->sizes);
    cfg->sizes = NULL;
    cfg->layer_count = 0;
}

static int parse_neurons(Config *cfg, const char *value)
{
    char local[LINE_LEN];
    char *p;
    int *sizes = NULL;
    int count = 0;
    int capacity = 0;
    copy_string(local, value, sizeof(local));
    p = local;
    while (*p)
    {
        char *token = p;
        int n;
        while (*p && *p != ',') p++;
        if (*p == ',')
        {
            *p = '\0';
            p++;
        }
        n = atoi(trim(token));
        if (n <= 0)
        {
            free(sizes);
            return 0;
        }
        if (count == capacity)
        {
            int new_capacity = capacity == 0 ? 4 : capacity * 2;
            int *new_sizes = (int *)realloc(sizes, (size_t)new_capacity * sizeof(int));
            if (!new_sizes) die("out of memory");
            sizes = new_sizes;
            capacity = new_capacity;
        }
        sizes[count++] = n;
    }
    if (count < 2)
    {
        free(sizes);
        return 0;
    }
    free(cfg->sizes);
    cfg->sizes = sizes;
    cfg->layer_count = count;
    return 1;
}

static int parse_config_line(Config *cfg, char *line)
{
    char *colon;
    char *key;
    char *value;
    char *comment = c_strchr(line, '#');
    if (comment) *comment = '\0';
    line = trim(line);
    if (*line == '\0') return 1;
    colon = c_strchr(line, ':');
    if (!colon) return 0;
    *colon = '\0';
    key = trim(line);
    value = trim(colon + 1);

    if (c_strcmp(key, "neurons") == 0) return parse_neurons(cfg, value);
    if (c_strcmp(key, "learning_rate") == 0) cfg->learning_rate = atof(value);
    else if (c_strcmp(key, "regularization") == 0) cfg->regularization = atof(value);
    else if (c_strcmp(key, "noise_probability") == 0) cfg->noise_probability = atof(value);
    else if (c_strcmp(key, "noise_delta") == 0) cfg->noise_delta = atof(value);
    else if (c_strcmp(key, "epochs") == 0) cfg->epochs = atoi(value);
    else if (c_strcmp(key, "train_limit") == 0) cfg->train_limit = atoi(value);
    else if (c_strcmp(key, "test_limit") == 0) cfg->test_limit = atoi(value);
    else if (c_strcmp(key, "seed") == 0) cfg->seed = (unsigned int)strtoul(value, NULL, 10);
    else if (c_strcmp(key, "train_images") == 0) copy_string(cfg->train_images, value, sizeof(cfg->train_images));
    else if (c_strcmp(key, "train_labels") == 0) copy_string(cfg->train_labels, value, sizeof(cfg->train_labels));
    else if (c_strcmp(key, "test_images") == 0) copy_string(cfg->test_images, value, sizeof(cfg->test_images));
    else if (c_strcmp(key, "test_labels") == 0) copy_string(cfg->test_labels, value, sizeof(cfg->test_labels));
    else if (c_strcmp(key, "model_path") == 0) copy_string(cfg->model_path, value, sizeof(cfg->model_path));
    else if (c_strcmp(key, "heatmap_path") == 0) copy_string(cfg->heatmap_path, value, sizeof(cfg->heatmap_path));
    else if (c_strcmp(key, "loss_path") == 0) copy_string(cfg->loss_path, value, sizeof(cfg->loss_path));
    else if (c_strcmp(key, "class_names") == 0) copy_string(cfg->class_names_path, value, sizeof(cfg->class_names_path));
    else if (c_strcmp(key, "transpose_images") == 0) cfg->transpose_images = atoi(value);
    else if (c_strcmp(key, "label_offset") == 0) cfg->label_offset = atoi(value);
    else
    {
        fprintf(stderr, "warning: unknown config key '%s'\n", key);
    }
    return 1;
}

static int load_config(const char *path, Config *cfg)
{
    FILE *fp;
    char line[LINE_LEN];
    int line_no = 0;
    config_defaults(cfg);
    fp = fopen(path, "r");
    if (!fp)
    {
        fprintf(stderr, "warning: cannot open %s, using defaults\n", path);
        return 1;
    }
    while (fgets(line, sizeof(line), fp))
    {
        line_no++;
        if (!parse_config_line(cfg, line))
        {
            fprintf(stderr, "config parse error at %s:%d\n", path, line_no);
            fclose(fp);
            return 0;
        }
    }
    fclose(fp);
    if (cfg->layer_count < 2 || cfg->sizes[0] != INPUT_SIZE || cfg->sizes[cfg->layer_count - 1] <= 1)
    {
        fprintf(stderr, "config must start with 784 inputs and end with at least 2 classes\n");
        return 0;
    }
    if (cfg->epochs <= 0) cfg->epochs = 1;
    if (cfg->train_limit <= 0) cfg->train_limit = 0;
    if (cfg->test_limit <= 0) cfg->test_limit = 0;
    cfg->noise_probability = clamp01(cfg->noise_probability);
    if (cfg->noise_delta < 0.0) cfg->noise_delta = 0.0;
    return 1;
}

static int read_be_u32(FILE *fp)
{
    unsigned char b[4];
    if (fread(b, 1, 4, fp) != 4) return -1;
    return ((int)b[0] << 24) | ((int)b[1] << 16) | ((int)b[2] << 8) | (int)b[3];
}

static void mnist_free(MnistData *data)
{
    free(data->pixels);
    free(data->labels);
    data->pixels = NULL;
    data->labels = NULL;
    data->count = 0;
    data->rows = 0;
    data->cols = 0;
}

static int load_mnist_images(const char *path, MnistData *data)
{
    FILE *fp = fopen(path, "rb");
    int magic;
    size_t bytes;
    if (!fp)
    {
        fprintf(stderr, "cannot open image file %s\n", path);
        return 0;
    }
    magic = read_be_u32(fp);
    data->count = read_be_u32(fp);
    data->rows = read_be_u32(fp);
    data->cols = read_be_u32(fp);
    if (magic != 2051 || data->count <= 0 || data->rows <= 0 || data->cols <= 0)
    {
        fprintf(stderr, "invalid IDX image file %s\n", path);
        fclose(fp);
        return 0;
    }
    bytes = (size_t)data->count * (size_t)data->rows * (size_t)data->cols;
    data->pixels = (unsigned char *)xmalloc(bytes);
    if (fread(data->pixels, 1, bytes, fp) != bytes)
    {
        fprintf(stderr, "cannot read image pixels from %s\n", path);
        fclose(fp);
        return 0;
    }
    fclose(fp);
    return 1;
}

static int load_mnist_labels(const char *path, MnistData *data)
{
    FILE *fp = fopen(path, "rb");
    int magic;
    int count;
    if (!fp)
    {
        fprintf(stderr, "cannot open label file %s\n", path);
        return 0;
    }
    magic = read_be_u32(fp);
    count = read_be_u32(fp);
    if (magic != 2049 || count != data->count || count <= 0)
    {
        fprintf(stderr, "invalid IDX label file %s\n", path);
        fclose(fp);
        return 0;
    }
    data->labels = (unsigned char *)xmalloc((size_t)count);
    if (fread(data->labels, 1, (size_t)count, fp) != (size_t)count)
    {
        fprintf(stderr, "cannot read labels from %s\n", path);
        fclose(fp);
        return 0;
    }
    fclose(fp);
    return 1;
}

static int load_mnist_pair(const char *images, const char *labels, MnistData *data)
{
    c_memset(data, 0, sizeof(*data));
    if (!load_mnist_images(images, data))
    {
        mnist_free(data);
        return 0;
    }
    if (!load_mnist_labels(labels, data))
    {
        mnist_free(data);
        return 0;
    }
    if (data->rows * data->cols != INPUT_SIZE)
    {
        fprintf(stderr, "expected 28x28 IDX images, got %dx%d\n", data->rows, data->cols);
        mnist_free(data);
        return 0;
    }
    return 1;
}

static void mnist_input(const MnistData *data, int index, double *input, int add_noise, const Config *cfg)
{
    int i;
    const unsigned char *src = data->pixels + (size_t)index * INPUT_SIZE;
    for (i = 0; i < INPUT_SIZE; i++)
    {
        int src_index = i;
        double value;
        if (cfg && cfg->transpose_images)
        {
            int y = i / IMAGE_SIDE;
            int x = i % IMAGE_SIDE;
            src_index = x * IMAGE_SIDE + y;
        }
        value = (double)src[src_index] / 255.0;
        if (add_noise && rand_unit() < cfg->noise_probability)
        {
            value += (rand_unit() < 0.5 ? -cfg->noise_delta : cfg->noise_delta);
        }
        input[i] = clamp01(value);
    }
}

static Network *network_create(const int *sizes, int layer_count, int randomize)
{
    int l;
    Network *net = (Network *)xcalloc(1, sizeof(Network));
    net->layer_count = layer_count;
    net->sizes = (int *)xcalloc((size_t)layer_count, sizeof(int));
    net->weights = (double **)xcalloc((size_t)layer_count, sizeof(double *));
    net->biases = (double **)xcalloc((size_t)layer_count, sizeof(double *));
    net->activations = (double **)xcalloc((size_t)layer_count, sizeof(double *));
    net->z_values = (double **)xcalloc((size_t)layer_count, sizeof(double *));
    net->deltas = (double **)xcalloc((size_t)layer_count, sizeof(double *));

    for (l = 0; l < layer_count; l++)
    {
        net->sizes[l] = sizes[l];
        net->activations[l] = (double *)xcalloc((size_t)sizes[l], sizeof(double));
        net->z_values[l] = (double *)xcalloc((size_t)sizes[l], sizeof(double));
        net->deltas[l] = (double *)xcalloc((size_t)sizes[l], sizeof(double));
    }
    for (l = 1; l < layer_count; l++)
    {
        int rows = sizes[l];
        int cols = sizes[l - 1];
        int i;
        double scale = sqrt(6.0 / (double)cols);
        net->weights[l] = (double *)xcalloc((size_t)rows * (size_t)cols, sizeof(double));
        net->biases[l] = (double *)xcalloc((size_t)rows, sizeof(double));
        if (randomize)
        {
            for (i = 0; i < rows * cols; i++)
            {
                net->weights[l][i] = (rand_unit() * 2.0 - 1.0) * scale;
            }
        }
    }
    return net;
}

static void network_free(Network *net)
{
    int l;
    if (!net) return;
    for (l = 0; l < net->layer_count; l++)
    {
        free(net->weights[l]);
        free(net->biases[l]);
        free(net->activations[l]);
        free(net->z_values[l]);
        free(net->deltas[l]);
    }
    free(net->weights);
    free(net->biases);
    free(net->activations);
    free(net->z_values);
    free(net->deltas);
    free(net->sizes);
    free(net);
}

static void softmax(double *values, int count)
{
    int i;
    double max_value = values[0];
    double sum = 0.0;
    for (i = 1; i < count; i++)
    {
        if (values[i] > max_value) max_value = values[i];
    }
    for (i = 0; i < count; i++)
    {
        values[i] = exp(values[i] - max_value);
        sum += values[i];
    }
    if (sum <= 0.0) sum = 1.0;
    for (i = 0; i < count; i++) values[i] /= sum;
}

static const double *network_forward(Network *net, const double *input)
{
    int l;
    c_memcpy(net->activations[0], input, (size_t)net->sizes[0] * sizeof(double));
    for (l = 1; l < net->layer_count; l++)
    {
        int rows = net->sizes[l];
        int cols = net->sizes[l - 1];
        int i;
        for (i = 0; i < rows; i++)
        {
            int j;
            double z = net->biases[l][i];
            double *wrow = net->weights[l] + (size_t)i * cols;
            for (j = 0; j < cols; j++) z += wrow[j] * net->activations[l - 1][j];
            net->z_values[l][i] = z;
            if (l == net->layer_count - 1)
            {
                net->activations[l][i] = z;
            }
            else
            {
                net->activations[l][i] = z > 0.0 ? z : 0.0;
            }
        }
        if (l == net->layer_count - 1) softmax(net->activations[l], rows);
    }
    return net->activations[net->layer_count - 1];
}

static int argmax(const double *values, int count)
{
    int i;
    int best = 0;
    for (i = 1; i < count; i++)
    {
        if (values[i] > values[best]) best = i;
    }
    return best;
}

static double cross_entropy(const double *probs, int count, int label)
{
    double p;
    if (label < 0 || label >= count) return 0.0;
    p = probs[label];
    if (p < 1e-12) p = 1e-12;
    return -log(p);
}

static double l2_penalty(const Network *net)
{
    int l;
    double sum = 0.0;
    for (l = 1; l < net->layer_count; l++)
    {
        int total = net->sizes[l] * net->sizes[l - 1];
        int i;
        for (i = 0; i < total; i++) sum += net->weights[l][i] * net->weights[l][i];
    }
    return sum;
}

static void network_backward_update(Network *net, int label, double learning_rate, double regularization)
{
    int last = net->layer_count - 1;
    int l;
    int i;
    for (i = 0; i < net->sizes[last]; i++)
    {
        net->deltas[last][i] = net->activations[last][i] - (i == label ? 1.0 : 0.0);
    }
    for (l = last - 1; l >= 1; l--)
    {
        int current = net->sizes[l];
        int next = net->sizes[l + 1];
        for (i = 0; i < current; i++)
        {
            int j;
            double sum = 0.0;
            for (j = 0; j < next; j++)
            {
                sum += net->weights[l + 1][(size_t)j * current + i] * net->deltas[l + 1][j];
            }
            net->deltas[l][i] = net->z_values[l][i] > 0.0 ? sum : 0.0;
        }
    }
    for (l = 1; l < net->layer_count; l++)
    {
        int rows = net->sizes[l];
        int cols = net->sizes[l - 1];
        for (i = 0; i < rows; i++)
        {
            int j;
            double delta = net->deltas[l][i];
            double *wrow = net->weights[l] + (size_t)i * cols;
            for (j = 0; j < cols; j++)
            {
                double grad = delta * net->activations[l - 1][j] + regularization * wrow[j];
                wrow[j] -= learning_rate * grad;
            }
            net->biases[l][i] -= learning_rate * delta;
        }
    }
}

static void shuffle_ints(int *values, int count)
{
    int i;
    for (i = count - 1; i > 0; i--)
    {
        int j = rand() % (i + 1);
        int tmp = values[i];
        values[i] = values[j];
        values[j] = tmp;
    }
}

static double evaluate_dataset(Network *net, const MnistData *data, int limit, int *correct_out, const Config *cfg)
{
    int i;
    int count = limit > 0 && limit < data->count ? limit : data->count;
    int classes = net->sizes[net->layer_count - 1];
    int correct = 0;
    double total_loss = 0.0;
    double *input = (double *)xcalloc(INPUT_SIZE, sizeof(double));
    for (i = 0; i < count; i++)
    {
        const double *probs;
        int label = data->labels[i] - (cfg ? cfg->label_offset : 0);
        mnist_input(data, i, input, 0, cfg);
        probs = network_forward(net, input);
        total_loss += cross_entropy(probs, classes, label);
        if (argmax(probs, classes) == label) correct++;
    }
    free(input);
    if (correct_out) *correct_out = correct;
    return count > 0 ? total_loss / (double)count : 0.0;
}

static int save_model(const char *path, const Network *net)
{
    FILE *fp = fopen(path, "w");
    int l;
    if (!fp)
    {
        fprintf(stderr, "cannot write model %s\n", path);
        return 0;
    }
    fprintf(fp, "%s\n", MODEL_MAGIC);
    fprintf(fp, "layers %d\n", net->layer_count);
    fprintf(fp, "sizes");
    for (l = 0; l < net->layer_count; l++) fprintf(fp, " %d", net->sizes[l]);
    fprintf(fp, "\n");
    for (l = 1; l < net->layer_count; l++)
    {
        int i;
        int weights = net->sizes[l] * net->sizes[l - 1];
        fprintf(fp, "layer %d\n", l);
        fprintf(fp, "biases");
        for (i = 0; i < net->sizes[l]; i++) fprintf(fp, " %.17g", net->biases[l][i]);
        fprintf(fp, "\nweights");
        for (i = 0; i < weights; i++) fprintf(fp, " %.17g", net->weights[l][i]);
        fprintf(fp, "\n");
    }
    fclose(fp);
    return 1;
}

static Network *load_model(const char *path)
{
    FILE *fp = fopen(path, "r");
    char magic[64];
    char word[64];
    int layers;
    int *sizes;
    int l;
    Network *net;
    if (!fp)
    {
        fprintf(stderr, "cannot open model %s\n", path);
        return NULL;
    }
    if (fscanf(fp, "%63s", magic) != 1 || c_strcmp(magic, MODEL_MAGIC) != 0)
    {
        fprintf(stderr, "invalid model file %s\n", path);
        fclose(fp);
        return NULL;
    }
    if (fscanf(fp, "%63s %d", word, &layers) != 2 || c_strcmp(word, "layers") != 0 || layers < 2)
    {
        fprintf(stderr, "invalid model layer header\n");
        fclose(fp);
        return NULL;
    }
    if (fscanf(fp, "%63s", word) != 1 || c_strcmp(word, "sizes") != 0)
    {
        fprintf(stderr, "invalid model sizes header\n");
        fclose(fp);
        return NULL;
    }
    sizes = (int *)xcalloc((size_t)layers, sizeof(int));
    for (l = 0; l < layers; l++)
    {
        if (fscanf(fp, "%d", &sizes[l]) != 1 || sizes[l] <= 0)
        {
            fprintf(stderr, "invalid model layer size\n");
            free(sizes);
            fclose(fp);
            return NULL;
        }
    }
    net = network_create(sizes, layers, 0);
    free(sizes);
    for (l = 1; l < net->layer_count; l++)
    {
        int i;
        int total = net->sizes[l] * net->sizes[l - 1];
        int layer_id;
        if (fscanf(fp, "%63s %d", word, &layer_id) != 2 || c_strcmp(word, "layer") != 0 || layer_id != l)
        {
            fprintf(stderr, "invalid model layer block\n");
            network_free(net);
            fclose(fp);
            return NULL;
        }
        if (fscanf(fp, "%63s", word) != 1 || c_strcmp(word, "biases") != 0)
        {
            fprintf(stderr, "invalid model biases header\n");
            network_free(net);
            fclose(fp);
            return NULL;
        }
        for (i = 0; i < net->sizes[l]; i++)
        {
            if (fscanf(fp, "%lf", &net->biases[l][i]) != 1)
            {
                fprintf(stderr, "invalid model bias value\n");
                network_free(net);
                fclose(fp);
                return NULL;
            }
        }
        if (fscanf(fp, "%63s", word) != 1 || c_strcmp(word, "weights") != 0)
        {
            fprintf(stderr, "invalid model weights header\n");
            network_free(net);
            fclose(fp);
            return NULL;
        }
        for (i = 0; i < total; i++)
        {
            if (fscanf(fp, "%lf", &net->weights[l][i]) != 1)
            {
                fprintf(stderr, "invalid model weight value\n");
                network_free(net);
                fclose(fp);
                return NULL;
            }
        }
    }
    fclose(fp);
    return net;
}

static int save_heatmap(const char *path, const Network *net)
{
    FILE *fp = fopen(path, "w");
    int l;
    if (!fp)
    {
        fprintf(stderr, "cannot write heatmap %s\n", path);
        return 0;
    }
    for (l = 1; l < net->layer_count - 1; l++)
    {
        int i;
        fprintf(fp, "layer %d size %d\n", l, net->sizes[l]);
        for (i = 0; i < net->sizes[l]; i++)
        {
            fprintf(fp, "%.8f%c", net->activations[l][i], (i + 1) % 16 == 0 ? '\n' : ' ');
        }
        if (net->sizes[l] % 16 != 0) fprintf(fp, "\n");
    }
    fclose(fp);
    return 1;
}

static void class_names_free(ClassNames *names)
{
    int i;
    if (!names) return;
    for (i = 0; i < names->count; i++) free(names->names[i]);
    free(names->names);
    names->names = NULL;
    names->count = 0;
}

static int class_names_init(ClassNames *names, int count)
{
    int i;
    names->count = count;
    names->names = (char **)xcalloc((size_t)count, sizeof(char *));
    for (i = 0; i < count; i++)
    {
        names->names[i] = (char *)xcalloc(32, sizeof(char));
        snprintf(names->names[i], 32, "%d", i);
    }
    return 1;
}

static int load_class_names(const char *path, int count, ClassNames *names)
{
    FILE *fp;
    class_names_init(names, count);
    if (!path || path[0] == '\0') return 1;
    fp = fopen(path, "r");
    if (!fp)
    {
        fprintf(stderr, "warning: cannot open class names %s, using numeric labels\n", path);
        return 1;
    }
    for (;;)
    {
        int index;
        int code;
        int read = fscanf(fp, "%d %d", &index, &code);
        if (read == EOF) break;
        if (read != 2)
        {
            char discard[128];
            if (fscanf(fp, "%127s", discard) != 1) break;
            continue;
        }
        if (index >= 0 && index < count)
        {
            if (code >= 32 && code <= 126)
            {
                names->names[index][0] = (char)code;
                names->names[index][1] = '\0';
            }
            else
            {
                snprintf(names->names[index], 32, "%d", code);
            }
        }
    }
    fclose(fp);
    return 1;
}

static const char *class_name_at(const ClassNames *names, int index)
{
    if (!names || !names->names || index < 0 || index >= names->count) return "";
    return names->names[index];
}

static Bitmap bitmap_create(int width, int height, unsigned char r, unsigned char g, unsigned char b)
{
    Bitmap bmp;
    int i;
    bmp.width = width;
    bmp.height = height;
    bmp.pixels = (unsigned char *)xmalloc((size_t)width * (size_t)height * 3u);
    for (i = 0; i < width * height; i++)
    {
        bmp.pixels[(size_t)i * 3u + 0u] = r;
        bmp.pixels[(size_t)i * 3u + 1u] = g;
        bmp.pixels[(size_t)i * 3u + 2u] = b;
    }
    return bmp;
}

static void bitmap_free(Bitmap *bmp)
{
    free(bmp->pixels);
    bmp->pixels = NULL;
    bmp->width = 0;
    bmp->height = 0;
}

static void bitmap_set(Bitmap *bmp, int x, int y, unsigned char r, unsigned char g, unsigned char b)
{
    size_t offset;
    if (x < 0 || y < 0 || x >= bmp->width || y >= bmp->height) return;
    offset = ((size_t)y * (size_t)bmp->width + (size_t)x) * 3u;
    bmp->pixels[offset + 0u] = r;
    bmp->pixels[offset + 1u] = g;
    bmp->pixels[offset + 2u] = b;
}

static void bitmap_fill_rect(Bitmap *bmp, int x, int y, int w, int h, unsigned char r, unsigned char g, unsigned char b)
{
    int yy;
    int xx;
    for (yy = y; yy < y + h; yy++)
    {
        for (xx = x; xx < x + w; xx++) bitmap_set(bmp, xx, yy, r, g, b);
    }
}

static void bitmap_line(Bitmap *bmp, int x0, int y0, int x1, int y1, unsigned char r, unsigned char g, unsigned char b)
{
    int dx = abs(x1 - x0);
    int sx = x0 < x1 ? 1 : -1;
    int dy = -abs(y1 - y0);
    int sy = y0 < y1 ? 1 : -1;
    int err = dx + dy;
    for (;;)
    {
        bitmap_set(bmp, x0, y0, r, g, b);
        if (x0 == x1 && y0 == y1) break;
        {
            int e2 = 2 * err;
            if (e2 >= dy)
            {
                err += dy;
                x0 += sx;
            }
            if (e2 <= dx)
            {
                err += dx;
                y0 += sy;
            }
        }
    }
}

static void bitmap_thick_line(Bitmap *bmp, int x0, int y0, int x1, int y1, int thickness,
                              unsigned char r, unsigned char g, unsigned char b)
                              {
    int t;
    if (thickness <= 1)
    {
        bitmap_line(bmp, x0, y0, x1, y1, r, g, b);
        return;
    }
    for (t = -thickness / 2; t <= thickness / 2; t++)
    {
        bitmap_line(bmp, x0, y0 + t, x1, y1 + t, r, g, b);
        bitmap_line(bmp, x0 + t, y0, x1 + t, y1, r, g, b);
    }
}

static void bitmap_circle(Bitmap *bmp, int cx, int cy, int radius, unsigned char r, unsigned char g, unsigned char b)
{
    int y;
    int x;
    for (y = -radius; y <= radius; y++)
    {
        for (x = -radius; x <= radius; x++)
        {
            if (x * x + y * y <= radius * radius) bitmap_set(bmp, cx + x, cy + y, r, g, b);
        }
    }
}

static void write_u16_le(FILE *fp, unsigned int value)
{
    fputc((int)(value & 255u), fp);
    fputc((int)((value >> 8) & 255u), fp);
}

static void write_u32_le(FILE *fp, unsigned int value)
{
    fputc((int)(value & 255u), fp);
    fputc((int)((value >> 8) & 255u), fp);
    fputc((int)((value >> 16) & 255u), fp);
    fputc((int)((value >> 24) & 255u), fp);
}

static int bitmap_save_bmp(const char *path, const Bitmap *bmp)
{
    FILE *fp = fopen(path, "wb");
    int row_stride = (bmp->width * 3 + 3) & ~3;
    unsigned int pixel_bytes = (unsigned int)row_stride * (unsigned int)bmp->height;
    unsigned int file_size = 54u + pixel_bytes;
    unsigned char *row;
    int y;
    if (!fp)
    {
        fprintf(stderr, "cannot write BMP %s\n", path);
        return 0;
    }
    fputc('B', fp);
    fputc('M', fp);
    write_u32_le(fp, file_size);
    write_u16_le(fp, 0);
    write_u16_le(fp, 0);
    write_u32_le(fp, 54u);
    write_u32_le(fp, 40u);
    write_u32_le(fp, (unsigned int)bmp->width);
    write_u32_le(fp, (unsigned int)bmp->height);
    write_u16_le(fp, 1u);
    write_u16_le(fp, 24u);
    write_u32_le(fp, 0u);
    write_u32_le(fp, pixel_bytes);
    write_u32_le(fp, 2835u);
    write_u32_le(fp, 2835u);
    write_u32_le(fp, 0u);
    write_u32_le(fp, 0u);
    row = (unsigned char *)xcalloc((size_t)row_stride, 1u);
    for (y = bmp->height - 1; y >= 0; y--)
    {
        int x;
        c_memset(row, 0, (size_t)row_stride);
        for (x = 0; x < bmp->width; x++)
        {
            size_t src = ((size_t)y * (size_t)bmp->width + (size_t)x) * 3u;
            int dst = x * 3;
            row[dst + 0] = bmp->pixels[src + 2u];
            row[dst + 1] = bmp->pixels[src + 1u];
            row[dst + 2] = bmp->pixels[src + 0u];
        }
        fwrite(row, 1, (size_t)row_stride, fp);
    }
    free(row);
    fclose(fp);
    return 1;
}

static const char **font_pattern(char ch)
{
    static const char *space[7] = {"00000", "00000", "00000", "00000", "00000", "00000", "00000"};
    static const char *zero[7] = {"01110", "10001", "10011", "10101", "11001", "10001", "01110"};
    static const char *one[7] = {"00100", "01100", "00100", "00100", "00100", "00100", "01110"};
    static const char *two[7] = {"01110", "10001", "00001", "00010", "00100", "01000", "11111"};
    static const char *three[7] = {"11110", "00001", "00001", "01110", "00001", "00001", "11110"};
    static const char *four[7] = {"00010", "00110", "01010", "10010", "11111", "00010", "00010"};
    static const char *five[7] = {"11111", "10000", "10000", "11110", "00001", "00001", "11110"};
    static const char *six[7] = {"01110", "10000", "10000", "11110", "10001", "10001", "01110"};
    static const char *seven[7] = {"11111", "00001", "00010", "00100", "01000", "01000", "01000"};
    static const char *eight[7] = {"01110", "10001", "10001", "01110", "10001", "10001", "01110"};
    static const char *nine[7] = {"01110", "10001", "10001", "01111", "00001", "00001", "01110"};
    static const char *a[7] = {"01110", "10001", "10001", "11111", "10001", "10001", "10001"};
    static const char *b[7] = {"11110", "10001", "10001", "11110", "10001", "10001", "11110"};
    static const char *letter_c[7] = {"01110", "10001", "10000", "10000", "10000", "10001", "01110"};
    static const char *d[7] = {"11110", "10001", "10001", "10001", "10001", "10001", "11110"};
    static const char *e[7] = {"11111", "10000", "10000", "11110", "10000", "10000", "11111"};
    static const char *f[7] = {"11111", "10000", "10000", "11110", "10000", "10000", "10000"};
    static const char *g[7] = {"01110", "10001", "10000", "10111", "10001", "10001", "01110"};
    static const char *h[7] = {"10001", "10001", "10001", "11111", "10001", "10001", "10001"};
    static const char *i[7] = {"01110", "00100", "00100", "00100", "00100", "00100", "01110"};
    static const char *j[7] = {"00001", "00001", "00001", "00001", "10001", "10001", "01110"};
    static const char *k[7] = {"10001", "10010", "10100", "11000", "10100", "10010", "10001"};
    static const char *l[7] = {"10000", "10000", "10000", "10000", "10000", "10000", "11111"};
    static const char *m[7] = {"10001", "11011", "10101", "10101", "10001", "10001", "10001"};
    static const char *n[7] = {"10001", "11001", "10101", "10011", "10001", "10001", "10001"};
    static const char *o[7] = {"01110", "10001", "10001", "10001", "10001", "10001", "01110"};
    static const char *p[7] = {"11110", "10001", "10001", "11110", "10000", "10000", "10000"};
    static const char *q[7] = {"01110", "10001", "10001", "10001", "10101", "10010", "01101"};
    static const char *r[7] = {"11110", "10001", "10001", "11110", "10100", "10010", "10001"};
    static const char *s[7] = {"01111", "10000", "10000", "01110", "00001", "00001", "11110"};
    static const char *t[7] = {"11111", "00100", "00100", "00100", "00100", "00100", "00100"};
    static const char *u[7] = {"10001", "10001", "10001", "10001", "10001", "10001", "01110"};
    static const char *v[7] = {"10001", "10001", "10001", "10001", "01010", "01010", "00100"};
    static const char *w[7] = {"10001", "10001", "10001", "10101", "10101", "10101", "01010"};
    static const char *x[7] = {"10001", "01010", "00100", "00100", "00100", "01010", "10001"};
    static const char *y[7] = {"10001", "01010", "00100", "00100", "00100", "00100", "00100"};
    static const char *z[7] = {"11111", "00001", "00010", "00100", "01000", "10000", "11111"};
    static const char *dot[7] = {"00000", "00000", "00000", "00000", "00000", "01100", "01100"};
    static const char *dash[7] = {"00000", "00000", "00000", "11111", "00000", "00000", "00000"};
    static const char *colon[7] = {"00000", "01100", "01100", "00000", "01100", "01100", "00000"};
    static const char *slash[7] = {"00001", "00010", "00010", "00100", "01000", "01000", "10000"};
    static const char *percent[7] = {"11001", "11010", "00010", "00100", "01000", "01011", "10011"};
    ch = (char)c_toupper((unsigned char)ch);
    switch (ch)
    {
        case '0': return zero;
        case '1': return one;
        case '2': return two;
        case '3': return three;
        case '4': return four;
        case '5': return five;
        case '6': return six;
        case '7': return seven;
        case '8': return eight;
        case '9': return nine;
        case 'A': return a;
        case 'B': return b;
        case 'C': return letter_c;
        case 'D': return d;
        case 'E': return e;
        case 'F': return f;
        case 'G': return g;
        case 'H': return h;
        case 'I': return i;
        case 'J': return j;
        case 'K': return k;
        case 'L': return l;
        case 'M': return m;
        case 'N': return n;
        case 'O': return o;
        case 'P': return p;
        case 'Q': return q;
        case 'R': return r;
        case 'S': return s;
        case 'T': return t;
        case 'U': return u;
        case 'V': return v;
        case 'W': return w;
        case 'X': return x;
        case 'Y': return y;
        case 'Z': return z;
        case '.': return dot;
        case '-': return dash;
        case ':': return colon;
        case '/': return slash;
        case '%': return percent;
        default: return space;
    }
}

static void bitmap_text(Bitmap *bmp, int x, int y, const char *text, int scale,
                        unsigned char r, unsigned char g, unsigned char b)
                        {
    int cursor = x;
    int ci;
    if (scale < 1) scale = 1;
    for (ci = 0; text[ci] != '\0'; ci++)
    {
        const char **pattern = font_pattern(text[ci]);
        int row;
        for (row = 0; row < 7; row++)
        {
            int col;
            for (col = 0; col < 5; col++)
            {
                if (pattern[row][col] == '1')
                {
                    bitmap_fill_rect(bmp, cursor + col * scale, y + row * scale, scale, scale, r, g, b);
                }
            }
        }
        cursor += 6 * scale;
    }
}

static void loss_history_free(LossHistory *history)
{
    free(history->epoch);
    free(history->train_loss);
    free(history->train_accuracy);
    free(history->validation_loss);
    free(history->validation_accuracy);
    c_memset(history, 0, sizeof(*history));
}

static int loss_history_push(LossHistory *history, double epoch, double train_loss, double train_accuracy,
                             double validation_loss, double validation_accuracy)
                             {
    if (history->count == history->capacity)
    {
        int new_capacity = history->capacity == 0 ? 16 : history->capacity * 2;
        double *epoch_new = (double *)xmalloc((size_t)new_capacity * sizeof(double));
        double *train_loss_new = (double *)xmalloc((size_t)new_capacity * sizeof(double));
        double *train_accuracy_new = (double *)xmalloc((size_t)new_capacity * sizeof(double));
        double *validation_loss_new = (double *)xmalloc((size_t)new_capacity * sizeof(double));
        double *validation_accuracy_new = (double *)xmalloc((size_t)new_capacity * sizeof(double));
        if (!epoch_new || !train_loss_new || !train_accuracy_new || !validation_loss_new || !validation_accuracy_new)
        {
            free(epoch_new);
            free(train_loss_new);
            free(train_accuracy_new);
            free(validation_loss_new);
            free(validation_accuracy_new);
            return 0;
        }
        if (history->count > 0)
        {
            c_memcpy(epoch_new, history->epoch, (size_t)history->count * sizeof(double));
            c_memcpy(train_loss_new, history->train_loss, (size_t)history->count * sizeof(double));
            c_memcpy(train_accuracy_new, history->train_accuracy, (size_t)history->count * sizeof(double));
            c_memcpy(validation_loss_new, history->validation_loss, (size_t)history->count * sizeof(double));
            c_memcpy(validation_accuracy_new, history->validation_accuracy, (size_t)history->count * sizeof(double));
        }
        free(history->epoch);
        free(history->train_loss);
        free(history->train_accuracy);
        free(history->validation_loss);
        free(history->validation_accuracy);
        history->epoch = epoch_new;
        history->train_loss = train_loss_new;
        history->train_accuracy = train_accuracy_new;
        history->validation_loss = validation_loss_new;
        history->validation_accuracy = validation_accuracy_new;
        history->capacity = new_capacity;
    }
    history->epoch[history->count] = epoch;
    history->train_loss[history->count] = train_loss;
    history->train_accuracy[history->count] = train_accuracy;
    history->validation_loss[history->count] = validation_loss;
    history->validation_accuracy[history->count] = validation_accuracy;
    history->count++;
    return 1;
}

static int load_loss_history(const char *path, LossHistory *history)
{
    FILE *fp = fopen(path, "r");
    char line[LINE_LEN];
    c_memset(history, 0, sizeof(*history));
    if (!fp)
    {
        fprintf(stderr, "cannot open loss history %s\n", path);
        return 0;
    }
    while (fgets(line, sizeof(line), fp))
    {
        double e;
        double tl;
        double ta;
        double vl;
        double va;
        if (sscanf(line, "%lf %lf %lf %lf %lf", &e, &tl, &ta, &vl, &va) == 5)
        {
            if (!loss_history_push(history, e, tl, ta, vl, va))
            {
                fclose(fp);
                loss_history_free(history);
                return 0;
            }
        }
    }
    fclose(fp);
    if (history->count == 0)
    {
        fprintf(stderr, "loss history has no data rows: %s\n", path);
        return 0;
    }
    return 1;
}

static double max2(double a, double b)
{
    return a > b ? a : b;
}

static double min2(double a, double b)
{
    return a < b ? a : b;
}

static int plot_x(double epoch, double min_epoch, double max_epoch, int left, int right)
{
    if (max_epoch <= min_epoch) return left;
    return left + (int)((epoch - min_epoch) * (double)(right - left) / (max_epoch - min_epoch) + 0.5);
}

static int plot_y(double value, double min_value, double max_value, int top, int bottom)
{
    if (max_value <= min_value) return bottom;
    return bottom - (int)((value - min_value) * (double)(bottom - top) / (max_value - min_value) + 0.5);
}

static void draw_panel(Bitmap *bmp, int left, int top, int right, int bottom,
                       const char *title, double min_value, double max_value)
                       {
    int i;
    char label[64];
    bitmap_fill_rect(bmp, left, top, right - left, bottom - top, 250, 252, 255);
    for (i = 0; i <= 4; i++)
    {
        int y = top + (bottom - top) * i / 4;
        bitmap_line(bmp, left, y, right, y, 220, 226, 235);
    }
    for (i = 0; i <= 10; i++)
    {
        int x = left + (right - left) * i / 10;
        bitmap_line(bmp, x, top, x, bottom, 235, 238, 244);
    }
    bitmap_thick_line(bmp, left, bottom, right, bottom, 2, 17, 24, 39);
    bitmap_thick_line(bmp, left, top, left, bottom, 2, 17, 24, 39);
    bitmap_text(bmp, left, top - 28, title, 3, 17, 24, 39);
    snprintf(label, sizeof(label), "%.2f", max_value);
    bitmap_text(bmp, 18, top - 8, label, 2, 75, 85, 99);
    snprintf(label, sizeof(label), "%.2f", min_value);
    bitmap_text(bmp, 18, bottom - 12, label, 2, 75, 85, 99);
}

static void draw_series(Bitmap *bmp, const double *epochs, const double *values, int count,
                        double min_epoch, double max_epoch, double min_value, double max_value,
                        int left, int top, int right, int bottom,
                        unsigned char r, unsigned char g, unsigned char b)
                        {
    int i;
    for (i = 0; i < count; i++)
    {
        int x = plot_x(epochs[i], min_epoch, max_epoch, left, right);
        int y = plot_y(values[i], min_value, max_value, top, bottom);
        bitmap_circle(bmp, x, y, 3, r, g, b);
        if (i > 0)
        {
            int px = plot_x(epochs[i - 1], min_epoch, max_epoch, left, right);
            int py = plot_y(values[i - 1], min_value, max_value, top, bottom);
            bitmap_thick_line(bmp, px, py, x, y, 3, r, g, b);
        }
    }
}

static int plot_loss_bitmap(const char *loss_path, const char *out_path)
{
    LossHistory history;
    Bitmap bmp;
    int i;
    double min_epoch;
    double max_epoch;
    double max_loss = 0.0;
    double min_acc = 1.0;
    int left = 110;
    int right = 1130;
    int loss_top = 110;
    int loss_bottom = 360;
    int acc_top = 470;
    int acc_bottom = 720;
    if (!load_loss_history(loss_path, &history)) return 0;
    min_epoch = history.epoch[0];
    max_epoch = history.epoch[history.count - 1];
    for (i = 0; i < history.count; i++)
    {
        max_loss = max2(max_loss, history.train_loss[i]);
        max_loss = max2(max_loss, history.validation_loss[i]);
        min_acc = min2(min_acc, history.train_accuracy[i]);
        min_acc = min2(min_acc, history.validation_accuracy[i]);
    }
    max_loss *= 1.1;
    if (max_loss < 0.01) max_loss = 0.01;
    min_acc -= 0.02;
    if (min_acc < 0.0) min_acc = 0.0;
    bmp = bitmap_create(1200, 800, 255, 255, 255);
    bitmap_text(&bmp, 110, 32, "TRAINING CURVES", 4, 17, 24, 39);

    draw_panel(&bmp, left, loss_top, right, loss_bottom, "LOSS", 0.0, max_loss);
    draw_series(&bmp, history.epoch, history.train_loss, history.count, min_epoch, max_epoch,
                0.0, max_loss, left, loss_top, right, loss_bottom, 37, 99, 235);
    draw_series(&bmp, history.epoch, history.validation_loss, history.count, min_epoch, max_epoch,
                0.0, max_loss, left, loss_top, right, loss_bottom, 220, 38, 38);

    draw_panel(&bmp, left, acc_top, right, acc_bottom, "ACCURACY", min_acc, 1.0);
    draw_series(&bmp, history.epoch, history.train_accuracy, history.count, min_epoch, max_epoch,
                min_acc, 1.0, left, acc_top, right, acc_bottom, 5, 150, 105);
    draw_series(&bmp, history.epoch, history.validation_accuracy, history.count, min_epoch, max_epoch,
                min_acc, 1.0, left, acc_top, right, acc_bottom, 217, 119, 6);

    bitmap_fill_rect(&bmp, 760, 38, 28, 8, 37, 99, 235);
    bitmap_text(&bmp, 800, 30, "TRAIN LOSS", 2, 17, 24, 39);
    bitmap_fill_rect(&bmp, 960, 38, 28, 8, 220, 38, 38);
    bitmap_text(&bmp, 1000, 30, "VAL LOSS", 2, 17, 24, 39);
    bitmap_fill_rect(&bmp, 760, 68, 28, 8, 5, 150, 105);
    bitmap_text(&bmp, 800, 60, "TRAIN ACC", 2, 17, 24, 39);
    bitmap_fill_rect(&bmp, 960, 68, 28, 8, 217, 119, 6);
    bitmap_text(&bmp, 1000, 60, "VAL ACC", 2, 17, 24, 39);
    bitmap_text(&bmp, 555, 748, "EPOCH", 2, 75, 85, 99);

    {
        char label[64];
        snprintf(label, sizeof(label), "%.0f", min_epoch);
        bitmap_text(&bmp, left - 8, 728, label, 2, 75, 85, 99);
        snprintf(label, sizeof(label), "%.0f", max_epoch);
        bitmap_text(&bmp, right - 18, 728, label, 2, 75, 85, 99);
    }

    if (!bitmap_save_bmp(out_path, &bmp))
    {
        bitmap_free(&bmp);
        loss_history_free(&history);
        return 0;
    }
    bitmap_free(&bmp);
    loss_history_free(&history);
    printf("saved training plot: %s\n", out_path);
    return 1;
}

static int heat_color(double value, double max_value, unsigned char *r, unsigned char *g, unsigned char *b)
{
    double t;
    if (max_value <= 0.0) max_value = 1.0;
    t = clamp01(value / max_value);
    if (t < 0.5)
    {
        double u = t / 0.5;
        *r = (unsigned char)(20.0 + 20.0 * u);
        *g = (unsigned char)(40.0 + 150.0 * u);
        *b = (unsigned char)(110.0 + 80.0 * u);
    }
    else
    {
        double u = (t - 0.5) / 0.5;
        *r = (unsigned char)(40.0 + 215.0 * u);
        *g = (unsigned char)(190.0 + 20.0 * u);
        *b = (unsigned char)(190.0 - 150.0 * u);
    }
    return 1;
}

static int load_heatmap_values(const char *path, double **values_out, int *count_out)
{
    FILE *fp = fopen(path, "r");
    double *values = NULL;
    int count = 0;
    int capacity = 0;
    char token[64];
    if (!fp)
    {
        fprintf(stderr, "cannot open heatmap %s\n", path);
        return 0;
    }
    while (fscanf(fp, "%63s", token) == 1)
    {
        if (c_strcmp(token, "layer") == 0)
        {
            int layer_id;
            int size;
            char size_word[64];
            int i;
            if (fscanf(fp, "%d %63s %d", &layer_id, size_word, &size) != 3 || c_strcmp(size_word, "size") != 0 || size <= 0)
            {
                free(values);
                fclose(fp);
                return 0;
            }
            (void)layer_id;
            if (count + size > capacity)
            {
                int new_capacity = capacity == 0 ? size : capacity;
                double *new_values;
                while (new_capacity < count + size) new_capacity *= 2;
                new_values = (double *)realloc(values, (size_t)new_capacity * sizeof(double));
                if (!new_values)
                {
                    free(values);
                    fclose(fp);
                    return 0;
                }
                values = new_values;
                capacity = new_capacity;
            }
            for (i = 0; i < size; i++)
            {
                if (fscanf(fp, "%lf", &values[count++]) != 1)
                {
                    free(values);
                    fclose(fp);
                    return 0;
                }
            }
        }
    }
    fclose(fp);
    if (count == 0)
    {
        fprintf(stderr, "heatmap has no values: %s\n", path);
        free(values);
        return 0;
    }
    *values_out = values;
    *count_out = count;
    return 1;
}

static int plot_heatmap_bitmap(const char *heatmap_path, const char *out_path)
{
    double *values = NULL;
    int count = 0;
    int cols;
    int rows;
    int cell;
    int left = 90;
    int top = 130;
    int i;
    double max_value = 0.0;
    Bitmap bmp;
    if (!load_heatmap_values(heatmap_path, &values, &count)) return 0;
    for (i = 0; i < count; i++)
    {
        if (values[i] > max_value) max_value = values[i];
    }
    cols = (int)ceil(sqrt((double)count));
    rows = (count + cols - 1) / cols;
    cell = 32;
    while (left + cols * cell > 1120 || top + rows * cell > 700) cell--;
    if (cell < 4) cell = 4;
    bmp = bitmap_create(1200, 800, 255, 255, 255);
    bitmap_text(&bmp, 90, 42, "HIDDEN ACTIVATION HEATMAP", 4, 17, 24, 39);
    for (i = 0; i < count; i++)
    {
        int x = left + (i % cols) * cell;
        int y = top + (i / cols) * cell;
        unsigned char r;
        unsigned char g;
        unsigned char b;
        heat_color(values[i], max_value, &r, &g, &b);
        bitmap_fill_rect(&bmp, x, y, cell - 1, cell - 1, r, g, b);
    }
    bitmap_line(&bmp, left, top, left + cols * cell, top, 17, 24, 39);
    bitmap_line(&bmp, left, top + rows * cell, left + cols * cell, top + rows * cell, 17, 24, 39);
    bitmap_line(&bmp, left, top, left, top + rows * cell, 17, 24, 39);
    bitmap_line(&bmp, left + cols * cell, top, left + cols * cell, top + rows * cell, 17, 24, 39);
    {
        char label[96];
        snprintf(label, sizeof(label), "VALUES: %d  MAX: %.2f", count, max_value);
        bitmap_text(&bmp, 90, 720, label, 2, 75, 85, 99);
    }
    if (!bitmap_save_bmp(out_path, &bmp))
    {
        bitmap_free(&bmp);
        free(values);
        return 0;
    }
    bitmap_free(&bmp);
    free(values);
    printf("saved heatmap plot: %s\n", out_path);
    return 1;
}

static void print_probabilities(const double *probs, int count, const ClassNames *names)
{
    int i;
    for (i = 0; i < count; i++)
    {
        const char *name = class_name_at(names, i);
        if (name[0] != '\0') printf("class %d (%s): %.6f\n", i, name, probs[i]);
        else printf("class %d: %.6f\n", i, probs[i]);
    }
}

static int train_command(const char *config_path)
{
    Config cfg;
    MnistData train;
    MnistData test;
    Network *net;
    FILE *loss_fp;
    double *input;
    int *indices;
    int train_count;
    int epoch;
    int classes;
    ClassNames class_names;

    if (!load_config(config_path, &cfg)) return 1;
    srand(cfg.seed);
    if (!load_mnist_pair(cfg.train_images, cfg.train_labels, &train))
    {
        config_free(&cfg);
        return 1;
    }
    if (!load_mnist_pair(cfg.test_images, cfg.test_labels, &test))
    {
        mnist_free(&train);
        config_free(&cfg);
        return 1;
    }

    train_count = cfg.train_limit > 0 && cfg.train_limit < train.count ? cfg.train_limit : train.count;
    classes = cfg.sizes[cfg.layer_count - 1];
    load_class_names(cfg.class_names_path, classes, &class_names);
    net = network_create(cfg.sizes, cfg.layer_count, 1);
    input = (double *)xcalloc(INPUT_SIZE, sizeof(double));
    indices = (int *)xcalloc((size_t)train_count, sizeof(int));
    loss_fp = fopen(cfg.loss_path, "w");
    if (!loss_fp) fprintf(stderr, "warning: cannot write %s\n", cfg.loss_path);
    if (loss_fp) fprintf(loss_fp, "epoch train_loss train_accuracy validation_loss validation_accuracy\n");
    for (epoch = 0; epoch < train_count; epoch++) indices[epoch] = epoch;

    printf("training samples: %d, test samples: %d\n", train_count, cfg.test_limit > 0 ? cfg.test_limit : test.count);
    printf("architecture:");
    for (epoch = 0; epoch < cfg.layer_count; epoch++) printf(" %d", cfg.sizes[epoch]);
    printf("\n");

    for (epoch = 1; epoch <= cfg.epochs; epoch++)
    {
        int i;
        int correct = 0;
        int val_correct = 0;
        double train_loss = 0.0;
        double val_loss;
        shuffle_ints(indices, train_count);
        for (i = 0; i < train_count; i++)
        {
            int idx = indices[i];
            int label = train.labels[idx] - cfg.label_offset;
            const double *probs;
            mnist_input(&train, idx, input, 1, &cfg);
            if (label < 0 || label >= classes) continue;
            probs = network_forward(net, input);
            train_loss += cross_entropy(probs, classes, label);
            if (argmax(probs, classes) == label) correct++;
            network_backward_update(net, label, cfg.learning_rate, cfg.regularization);
        }
        train_loss = train_loss / (double)train_count + 0.5 * cfg.regularization * l2_penalty(net) / (double)train_count;
        val_loss = evaluate_dataset(net, &test, cfg.test_limit, &val_correct, &cfg);
        if (loss_fp)
        {
            int val_count = cfg.test_limit > 0 && cfg.test_limit < test.count ? cfg.test_limit : test.count;
            fprintf(loss_fp, "%d %.8f %.6f %.8f %.6f\n",
                    epoch,
                    train_loss,
                    (double)correct / (double)train_count,
                    val_loss,
                    (double)val_correct / (double)val_count);
            fflush(loss_fp);
        }
        if (epoch == 1 || epoch % 10 == 0 || epoch == cfg.epochs)
        {
            int val_count = cfg.test_limit > 0 && cfg.test_limit < test.count ? cfg.test_limit : test.count;
            printf("epoch %d/%d loss=%.6f train_acc=%.4f val_loss=%.6f val_acc=%.4f\n",
                   epoch,
                   cfg.epochs,
                   train_loss,
                   (double)correct / (double)train_count,
                   val_loss,
                   (double)val_correct / (double)val_count);
        }
    }

    if (!save_model(cfg.model_path, net))
    {
        free(indices);
        free(input);
        network_free(net);
        class_names_free(&class_names);
        mnist_free(&train);
        mnist_free(&test);
        config_free(&cfg);
        if (loss_fp) fclose(loss_fp);
        return 1;
    }

    mnist_input(&test, 0, input, 0, &cfg);
    printf("probabilities for test sample 0, true label %d:\n", test.labels[0] - cfg.label_offset);
    print_probabilities(network_forward(net, input), classes, &class_names);
    save_heatmap(cfg.heatmap_path, net);
    printf("saved model: %s\n", cfg.model_path);
    printf("saved heatmap: %s\n", cfg.heatmap_path);
    printf("saved loss history: %s\n", cfg.loss_path);

    if (loss_fp) fclose(loss_fp);
    free(indices);
    free(input);
    network_free(net);
    class_names_free(&class_names);
    mnist_free(&train);
    mnist_free(&test);
    config_free(&cfg);
    return 0;
}

static unsigned short read_le_u16(FILE *fp)
{
    unsigned char b[2];
    if (fread(b, 1, 2, fp) != 2) return 0;
    return (unsigned short)(b[0] | ((unsigned short)b[1] << 8));
}

static unsigned int read_le_u32(FILE *fp)
{
    unsigned char b[4];
    if (fread(b, 1, 4, fp) != 4) return 0;
    return (unsigned int)b[0] | ((unsigned int)b[1] << 8) | ((unsigned int)b[2] << 16) | ((unsigned int)b[3] << 24);
}

static int read_le_i32(FILE *fp)
{
    return (int)read_le_u32(fp);
}

static void normalize_and_resize(const double *src, int width, int height, double *out)
{
    int x;
    int y;
    double border_sum = 0.0;
    int border_count = 0;
    int invert;
    for (y = 0; y < height; y++)
    {
        for (x = 0; x < width; x++)
        {
            if (x == 0 || y == 0 || x == width - 1 || y == height - 1)
            {
                border_sum += src[(size_t)y * width + x];
                border_count++;
            }
        }
    }
    invert = border_count > 0 && border_sum / (double)border_count > 0.5;
    for (y = 0; y < IMAGE_SIDE; y++)
    {
        int sy = y * height / IMAGE_SIDE;
        for (x = 0; x < IMAGE_SIDE; x++)
        {
            int sx = x * width / IMAGE_SIDE;
            double v = src[(size_t)sy * width + sx];
            out[y * IMAGE_SIDE + x] = invert ? 1.0 - v : v;
        }
    }
}

static int read_pnm_token(FILE *fp, char *buf, int size)
{
    int c;
    int len = 0;
    do
    {
        c = fgetc(fp);
        if (c == '#')
        {
            while (c != EOF && c != '\n') c = fgetc(fp);
        }
    } while (c != EOF && c_isspace(c));
    if (c == EOF) return 0;
    while (c != EOF && !c_isspace(c))
    {
        if (c == '#')
        {
            while (c != EOF && c != '\n') c = fgetc(fp);
            break;
        }
        if (len < size - 1) buf[len++] = (char)c;
        c = fgetc(fp);
    }
    buf[len] = '\0';
    return len > 0;
}

static int load_pgm(const char *path, double *out)
{
    FILE *fp = fopen(path, "rb");
    char token[64];
    int binary;
    int width;
    int height;
    int max_value;
    double *src;
    int i;
    if (!fp)
    {
        fprintf(stderr, "cannot open image %s\n", path);
        return 0;
    }
    if (!read_pnm_token(fp, token, sizeof(token)))
    {
        fclose(fp);
        return 0;
    }
    binary = c_strcmp(token, "P5") == 0;
    if (!binary && c_strcmp(token, "P2") != 0)
    {
        fprintf(stderr, "PGM file must be P2 or P5: %s\n", path);
        fclose(fp);
        return 0;
    }
    if (!read_pnm_token(fp, token, sizeof(token)))
    {
        fclose(fp);
        return 0;
    }
    width = atoi(token);
    if (!read_pnm_token(fp, token, sizeof(token)))
    {
        fclose(fp);
        return 0;
    }
    height = atoi(token);
    if (!read_pnm_token(fp, token, sizeof(token)))
    {
        fclose(fp);
        return 0;
    }
    max_value = atoi(token);
    if (width <= 0 || height <= 0 || max_value <= 0)
    {
        fclose(fp);
        return 0;
    }
    src = (double *)xcalloc((size_t)width * (size_t)height, sizeof(double));
    if (binary)
    {
        for (i = 0; i < width * height; i++)
        {
            int v = fgetc(fp);
            if (v == EOF)
            {
                free(src);
                fclose(fp);
                return 0;
            }
            src[i] = clamp01((double)v / (double)max_value);
        }
    }
    else
    {
        for (i = 0; i < width * height; i++)
        {
            if (!read_pnm_token(fp, token, sizeof(token)))
            {
                free(src);
                fclose(fp);
                return 0;
            }
            src[i] = clamp01((double)atoi(token) / (double)max_value);
        }
    }
    normalize_and_resize(src, width, height, out);
    free(src);
    fclose(fp);
    return 1;
}

static int load_bmp(const char *path, double *out)
{
    FILE *fp = fopen(path, "rb");
    unsigned short type;
    unsigned int data_offset;
    unsigned int dib_size;
    int width;
    int height_signed;
    int height;
    unsigned short planes;
    unsigned short bpp;
    unsigned int compression;
    unsigned int colors_used;
    unsigned int row_stride;
    unsigned char *row;
    double *palette = NULL;
    double *src;
    int top_down;
    int y;
    if (!fp)
    {
        fprintf(stderr, "cannot open image %s\n", path);
        return 0;
    }
    type = read_le_u16(fp);
    if (type != 0x4D42)
    {
        fprintf(stderr, "not a BMP file: %s\n", path);
        fclose(fp);
        return 0;
    }
    (void)read_le_u32(fp);
    (void)read_le_u16(fp);
    (void)read_le_u16(fp);
    data_offset = read_le_u32(fp);
    dib_size = read_le_u32(fp);
    if (dib_size < 40)
    {
        fprintf(stderr, "unsupported BMP DIB header: %s\n", path);
        fclose(fp);
        return 0;
    }
    width = read_le_i32(fp);
    height_signed = read_le_i32(fp);
    top_down = height_signed < 0;
    height = top_down ? -height_signed : height_signed;
    planes = read_le_u16(fp);
    bpp = read_le_u16(fp);
    compression = read_le_u32(fp);
    (void)read_le_u32(fp);
    (void)read_le_i32(fp);
    (void)read_le_i32(fp);
    colors_used = read_le_u32(fp);
    (void)read_le_u32(fp);
    if (planes != 1 || compression != 0 || width <= 0 || height <= 0 || (bpp != 24 && bpp != 8))
    {
        fprintf(stderr, "BMP must be uncompressed 8-bit or 24-bit: %s\n", path);
        fclose(fp);
        return 0;
    }
    if (bpp == 8)
    {
        unsigned int palette_count = colors_used == 0 ? 256u : colors_used;
        unsigned int i;
        if (palette_count > 256u) palette_count = 256u;
        palette = (double *)xcalloc(256u, sizeof(double));
        for (i = 0; i < 256u; i++) palette[i] = (double)i / 255.0;
        for (i = 0; i < palette_count; i++)
        {
            int b = fgetc(fp);
            int g = fgetc(fp);
            int r = fgetc(fp);
            (void)fgetc(fp);
            if (b == EOF || g == EOF || r == EOF)
            {
                free(palette);
                fclose(fp);
                return 0;
            }
            palette[i] = clamp01((0.114 * (double)b + 0.587 * (double)g + 0.299 * (double)r) / 255.0);
        }
    }
    if (fseek(fp, (long)data_offset, SEEK_SET) != 0)
    {
        free(palette);
        fclose(fp);
        return 0;
    }
    row_stride = ((unsigned int)width * bpp + 31u) / 32u * 4u;
    row = (unsigned char *)xmalloc(row_stride);
    src = (double *)xcalloc((size_t)width * (size_t)height, sizeof(double));
    for (y = 0; y < height; y++)
    {
        int target_y = top_down ? y : (height - 1 - y);
        int x;
        if (fread(row, 1, row_stride, fp) != row_stride)
        {
            free(src);
            free(row);
            free(palette);
            fclose(fp);
            return 0;
        }
        for (x = 0; x < width; x++)
        {
            if (bpp == 24)
            {
                int offset = x * 3;
                unsigned char b = row[offset];
                unsigned char g = row[offset + 1];
                unsigned char r = row[offset + 2];
                src[(size_t)target_y * width + x] = clamp01((0.114 * b + 0.587 * g + 0.299 * r) / 255.0);
            }
            else
            {
                unsigned char index = row[x];
                src[(size_t)target_y * width + x] = palette ? palette[index] : (double)index / 255.0;
            }
        }
    }
    normalize_and_resize(src, width, height, out);
    free(src);
    free(row);
    free(palette);
    fclose(fp);
    return 1;
}

static int parse_csv_image_line(char *line, double *out, int *label_out)
{
    char *p = line;
    double values[INPUT_SIZE + 1];
    int count = 0;
    while (*p && count < INPUT_SIZE + 1)
    {
        char *end;
        double v;
        while (*p == ',' || c_isspace((unsigned char)*p)) p++;
        if (*p == '\0') break;
        v = strtod(p, &end);
        if (end == p) break;
        values[count++] = v;
        p = end;
        while (*p && *p != ',')
        {
            if (!c_isspace((unsigned char)*p)) break;
            p++;
        }
        if (*p == ',') p++;
    }
    if (count != INPUT_SIZE && count != INPUT_SIZE + 1) return 0;
    if (count == INPUT_SIZE + 1)
    {
        int i;
        if (label_out) *label_out = (int)values[0];
        for (i = 0; i < INPUT_SIZE; i++)
        {
            double v = values[i + 1];
            out[i] = clamp01(v > 1.0 ? v / 255.0 : v);
        }
    }
    else
    {
        int i;
        if (label_out) *label_out = -1;
        for (i = 0; i < INPUT_SIZE; i++)
        {
            double v = values[i];
            out[i] = clamp01(v > 1.0 ? v / 255.0 : v);
        }
    }
    return 1;
}

static int load_csv_image(const char *path, double *out, int *label_out)
{
    FILE *fp = fopen(path, "r");
    char line[LINE_LEN];
    if (!fp)
    {
        fprintf(stderr, "cannot open CSV image %s\n", path);
        return 0;
    }
    while (fgets(line, sizeof(line), fp))
    {
        char *s = trim(line);
        if (*s == '\0' || *s == '#') continue;
        if (!parse_csv_image_line(s, out, label_out))
        {
            fclose(fp);
            return 0;
        }
        fclose(fp);
        return 1;
    }
    fclose(fp);
    return 0;
}

static int has_extension(const char *path, const char *ext)
{
    size_t path_len = c_strlen(path);
    size_t ext_len = c_strlen(ext);
    size_t i;
    if (path_len < ext_len) return 0;
    path += path_len - ext_len;
    for (i = 0; i < ext_len; i++)
    {
        if (c_tolower((unsigned char)path[i]) != c_tolower((unsigned char)ext[i])) return 0;
    }
    return 1;
}

static int load_image_any(const char *path, double *out, int *label_out)
{
    if (label_out) *label_out = -1;
    if (has_extension(path, ".pgm")) return load_pgm(path, out);
    if (has_extension(path, ".bmp")) return load_bmp(path, out);
    if (has_extension(path, ".csv") || has_extension(path, ".txt")) return load_csv_image(path, out, label_out);
    fprintf(stderr, "unsupported image format: %s (use .pgm, .bmp, .csv)\n", path);
    return 0;
}

static int predict_loaded(Network *net, const Config *cfg, const ClassNames *class_names, const char *name, const double *input, int known_label)
{
    const double *probs = network_forward(net, input);
    int classes = net->sizes[net->layer_count - 1];
    int pred = argmax(probs, classes);
    const char *pred_name = class_name_at(class_names, pred);
    if (pred_name[0] != '\0') printf("%s -> predicted=%d (%s) confidence=%.6f", name, pred, pred_name, probs[pred]);
    else printf("%s -> predicted=%d confidence=%.6f", name, pred, probs[pred]);
    if (known_label >= 0)
    {
        const char *label_name = class_name_at(class_names, known_label);
        if (label_name[0] != '\0') printf(" label=%d (%s)", known_label, label_name);
        else printf(" label=%d", known_label);
    }
    printf("\n");
    print_probabilities(probs, classes, class_names);
    save_heatmap(cfg->heatmap_path, net);
    return pred;
}

static int predict_command(const char *config_path, const char *image_path)
{
    Config cfg;
    Network *net;
    double *input;
    ClassNames class_names;
    int label = -1;
    int result = 0;
    if (!load_config(config_path, &cfg)) return 1;
    net = load_model(cfg.model_path);
    if (!net)
    {
        config_free(&cfg);
        return 1;
    }
    load_class_names(cfg.class_names_path, net->sizes[net->layer_count - 1], &class_names);
    input = (double *)xcalloc(INPUT_SIZE, sizeof(double));
    if (!load_image_any(image_path, input, &label)) result = 1;
    else
    {
        if (label >= 0) label -= cfg.label_offset;
        predict_loaded(net, &cfg, &class_names, image_path, input, label);
    }
    free(input);
    class_names_free(&class_names);
    network_free(net);
    config_free(&cfg);
    return result;
}

static int predict_list_command(const char *config_path, const char *list_path)
{
    Config cfg;
    Network *net;
    FILE *fp;
    char line[MAX_PATH_LEN];
    double *input;
    ClassNames class_names;
    int total = 0;
    int correct = 0;
    int labeled = 0;
    int result = 0;
    if (!load_config(config_path, &cfg)) return 1;
    net = load_model(cfg.model_path);
    if (!net)
    {
        config_free(&cfg);
        return 1;
    }
    load_class_names(cfg.class_names_path, net->sizes[net->layer_count - 1], &class_names);
    fp = fopen(list_path, "r");
    if (!fp)
    {
        fprintf(stderr, "cannot open list %s\n", list_path);
        class_names_free(&class_names);
        network_free(net);
        config_free(&cfg);
        return 1;
    }
    input = (double *)xcalloc(INPUT_SIZE, sizeof(double));
    while (fgets(line, sizeof(line), fp))
    {
        char *path = trim(line);
        int label = -1;
        int pred;
        if (*path == '\0' || *path == '#') continue;
        if (!load_image_any(path, input, &label))
        {
            result = 1;
            continue;
        }
        if (label >= 0) label -= cfg.label_offset;
        pred = predict_loaded(net, &cfg, &class_names, path, input, label);
        total++;
        if (label >= 0)
        {
            labeled++;
            if (pred == label) correct++;
        }
    }
    if (labeled > 0) printf("batch accuracy: %d/%d = %.4f\n", correct, labeled, (double)correct / (double)labeled);
    printf("processed files: %d\n", total);
    free(input);
    class_names_free(&class_names);
    fclose(fp);
    network_free(net);
    config_free(&cfg);
    return result;
}

static int predict_csv_command(const char *config_path, const char *csv_path)
{
    Config cfg;
    Network *net;
    FILE *fp;
    char line[LINE_LEN];
    double *input;
    ClassNames class_names;
    int row = 0;
    int total = 0;
    int labeled = 0;
    int correct = 0;
    int result = 0;
    if (!load_config(config_path, &cfg)) return 1;
    net = load_model(cfg.model_path);
    if (!net)
    {
        config_free(&cfg);
        return 1;
    }
    load_class_names(cfg.class_names_path, net->sizes[net->layer_count - 1], &class_names);
    fp = fopen(csv_path, "r");
    if (!fp)
    {
        fprintf(stderr, "cannot open CSV %s\n", csv_path);
        class_names_free(&class_names);
        network_free(net);
        config_free(&cfg);
        return 1;
    }
    input = (double *)xcalloc(INPUT_SIZE, sizeof(double));
    while (fgets(line, sizeof(line), fp))
    {
        char *s;
        int label = -1;
        const double *probs;
        int pred;
        row++;
        s = trim(line);
        if (*s == '\0' || *s == '#') continue;
        if (!parse_csv_image_line(s, input, &label))
        {
            if (row == 1) continue;
            fprintf(stderr, "bad CSV row %d\n", row);
            result = 1;
            continue;
        }
        probs = network_forward(net, input);
        pred = argmax(probs, net->sizes[net->layer_count - 1]);
        if (label >= 0) label -= cfg.label_offset;
        printf("row %d -> predicted=%d", row, pred);
        if (class_name_at(&class_names, pred)[0] != '\0') printf(" (%s)", class_name_at(&class_names, pred));
        printf(" confidence=%.6f", probs[pred]);
        if (label >= 0)
        {
            printf(" label=%d", label);
            if (class_name_at(&class_names, label)[0] != '\0') printf(" (%s)", class_name_at(&class_names, label));
        }
        printf("\n");
        total++;
        if (label >= 0)
        {
            labeled++;
            if (pred == label) correct++;
        }
    }
    if (total > 0) save_heatmap(cfg.heatmap_path, net);
    if (labeled > 0) printf("CSV accuracy: %d/%d = %.4f\n", correct, labeled, (double)correct / (double)labeled);
    printf("processed rows: %d\n", total);
    free(input);
    class_names_free(&class_names);
    fclose(fp);
    network_free(net);
    config_free(&cfg);
    return result;
}

static int eval_command(const char *config_path)
{
    Config cfg;
    MnistData test;
    Network *net;
    int correct;
    int count;
    double loss;
    if (!load_config(config_path, &cfg)) return 1;
    net = load_model(cfg.model_path);
    if (!net)
    {
        config_free(&cfg);
        return 1;
    }
    if (!load_mnist_pair(cfg.test_images, cfg.test_labels, &test))
    {
        network_free(net);
        config_free(&cfg);
        return 1;
    }
    count = cfg.test_limit > 0 && cfg.test_limit < test.count ? cfg.test_limit : test.count;
    loss = evaluate_dataset(net, &test, cfg.test_limit, &correct, &cfg);
    printf("eval loss=%.6f accuracy=%d/%d %.4f\n", loss, correct, count, (double)correct / (double)count);
    mnist_free(&test);
    network_free(net);
    config_free(&cfg);
    return 0;
}

static int export_pgm_command(const char *config_path, const char *split, const char *index_text, const char *out_path)
{
    Config cfg;
    MnistData data;
    int index = atoi(index_text);
    FILE *fp;
    int i;
    double *input;
    if (!load_config(config_path, &cfg)) return 1;
    if (c_strcmp(split, "train") == 0)
    {
        if (!load_mnist_pair(cfg.train_images, cfg.train_labels, &data))
        {
            config_free(&cfg);
            return 1;
        }
    }
    else if (c_strcmp(split, "test") == 0)
    {
        if (!load_mnist_pair(cfg.test_images, cfg.test_labels, &data))
        {
            config_free(&cfg);
            return 1;
        }
    }
    else
    {
        fprintf(stderr, "split must be train or test\n");
        config_free(&cfg);
        return 1;
    }
    if (index < 0 || index >= data.count)
    {
        fprintf(stderr, "index out of range 0..%d\n", data.count - 1);
        mnist_free(&data);
        config_free(&cfg);
        return 1;
    }
    fp = fopen(out_path, "w");
    if (!fp)
    {
        fprintf(stderr, "cannot write %s\n", out_path);
        mnist_free(&data);
        config_free(&cfg);
        return 1;
    }
    input = (double *)xcalloc(INPUT_SIZE, sizeof(double));
    mnist_input(&data, index, input, 0, &cfg);
    fprintf(fp, "P2\n%d %d\n255\n", IMAGE_SIDE, IMAGE_SIDE);
    for (i = 0; i < INPUT_SIZE; i++)
    {
        fprintf(fp, "%d%c", (int)(clamp01(input[i]) * 255.0 + 0.5), (i + 1) % IMAGE_SIDE == 0 ? '\n' : ' ');
    }
    free(input);
    fclose(fp);
    printf("saved %s sample %d label=%d to %s\n", split, index, data.labels[index] - cfg.label_offset, out_path);
    mnist_free(&data);
    config_free(&cfg);
    return 0;
}

static int plot_loss_command(const char *config_path, const char *out_path)
{
    Config cfg;
    int ok;
    if (!load_config(config_path, &cfg)) return 1;
    ok = plot_loss_bitmap(cfg.loss_path, out_path);
    config_free(&cfg);
    return ok ? 0 : 1;
}

static int plot_heatmap_command(const char *config_path, const char *out_path)
{
    Config cfg;
    int ok;
    if (!load_config(config_path, &cfg)) return 1;
    ok = plot_heatmap_bitmap(cfg.heatmap_path, out_path);
    config_free(&cfg);
    return ok ? 0 : 1;
}

static void usage(void)
{
    printf("digitnet: fully connected handwritten symbol classifier in C\n");
    printf("usage:\n");
    printf("  digitnet train <config.txt>\n");
    printf("  digitnet eval <config.txt>\n");
    printf("  digitnet predict <config.txt> <image.pgm|image.bmp|row.csv>\n");
    printf("  digitnet predict-list <config.txt> <paths.txt>\n");
    printf("  digitnet predict-csv <config.txt> <rows.csv>\n");
    printf("  digitnet export-pgm <config.txt> <train|test> <index> <out.pgm>\n");
    printf("  digitnet plot-loss <config.txt> <out.bmp>\n");
    printf("  digitnet plot-heatmap <config.txt> <out.bmp>\n");
}

int main(int argc, char **argv)
{
    if (argc < 3)
    {
        usage();
        return 1;
    }
    if (c_strcmp(argv[1], "train") == 0) return train_command(argv[2]);
    if (c_strcmp(argv[1], "eval") == 0) return eval_command(argv[2]);
    if (c_strcmp(argv[1], "predict") == 0)
    {
        if (argc < 4)
        {
            usage();
            return 1;
        }
        return predict_command(argv[2], argv[3]);
    }
    if (c_strcmp(argv[1], "predict-list") == 0)
    {
        if (argc < 4)
        {
            usage();
            return 1;
        }
        return predict_list_command(argv[2], argv[3]);
    }
    if (c_strcmp(argv[1], "predict-csv") == 0)
    {
        if (argc < 4)
        {
            usage();
            return 1;
        }
        return predict_csv_command(argv[2], argv[3]);
    }
    if (c_strcmp(argv[1], "export-pgm") == 0)
    {
        if (argc < 6)
        {
            usage();
            return 1;
        }
        return export_pgm_command(argv[2], argv[3], argv[4], argv[5]);
    }
    if (c_strcmp(argv[1], "plot-loss") == 0)
    {
        if (argc < 4)
        {
            usage();
            return 1;
        }
        return plot_loss_command(argv[2], argv[3]);
    }
    if (c_strcmp(argv[1], "plot-heatmap") == 0)
    {
        if (argc < 4)
        {
            usage();
            return 1;
        }
        return plot_heatmap_command(argv[2], argv[3]);
    }
    usage();
    return 1;
}
