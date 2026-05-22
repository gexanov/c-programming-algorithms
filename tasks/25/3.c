#include <stdio.h>
#include <stdlib.h>

#define CHUNK_SIZE 100000

int compare_ints(const void *a, const void *b) 
{
    int x = *(const int *)a;
    int y = *(const int *)b;

    if (x < y) 
    {
        return -1;
    }

    if (x > y) 
    {
        return 1;
    }

    return 0;
}

int seek_int(FILE *file, long long index) 
{
#ifdef _WIN32
    return _fseeki64(file, index * (long long)sizeof(int), SEEK_SET);
#else
    return fseeko(file, index * (long long)sizeof(int), SEEK_SET);
#endif
}

long long min_ll(long long a, long long b) 
{
    if (a < b) 
    {
        return a;
    }

    return b;
}

void merge_runs(FILE *left_file, FILE *right_file, FILE *to, long long left_count, long long right_count) 
{
    int left_value = 0;
    int right_value = 0;
    int has_left = 0;
    int has_right = 0;

    if (left_count > 0 && fread(&left_value, sizeof(int), 1, left_file) == 1) 
    {
        has_left = 1;
        --left_count;
    }

    if (right_count > 0 && fread(&right_value, sizeof(int), 1, right_file) == 1) 
    {
        has_right = 1;
        --right_count;
    }

    while (has_left || has_right) 
    {
        if (!has_right || (has_left && left_value <= right_value)) 
        {
            fwrite(&left_value, sizeof(int), 1, to);

            if (left_count > 0 && fread(&left_value, sizeof(int), 1, left_file) == 1) 
            {
                --left_count;
            }
            else 
            {
                has_left = 0;
            }
        }
        else 
        {
            fwrite(&right_value, sizeof(int), 1, to);

            if (right_count > 0 && fread(&right_value, sizeof(int), 1, right_file) == 1) 
            {
                --right_count;
            }
            else 
            {
                has_right = 0;
            }
        }
    }
}

int create_sorted_runs(FILE *in, const char *file_name, long long n, int *buffer) 
{
    FILE *temp = fopen(file_name, "wb");
    long long read_total = 0;

    if (temp == NULL) 
    {
        return 0;
    }

    while (read_total < n) 
    {
        int count = 0;
        int limit = (int)min_ll(CHUNK_SIZE, n - read_total);

        while (count < limit && fscanf(in, "%d", &buffer[count]) == 1) 
        {
            ++count;
        }

        qsort(buffer, count, sizeof(int), compare_ints);
        fwrite(buffer, sizeof(int), count, temp);
        read_total += count;

        if (count < limit) 
        {
            break;
        }
    }

    fclose(temp);
    return 1;
}

int merge_file(const char *from_name, const char *to_name, long long n, long long run_size) 
{
    FILE *left_file = fopen(from_name, "rb");
    FILE *right_file = fopen(from_name, "rb");
    FILE *to = fopen(to_name, "wb");
    long long position = 0;

    if (left_file == NULL || right_file == NULL || to == NULL) 
    {
        if (left_file != NULL) 
        {
            fclose(left_file);
        }

        if (right_file != NULL) 
        {
            fclose(right_file);
        }

        if (to != NULL) 
        {
            fclose(to);
        }

        return 0;
    }

    while (position < n) 
    {
        long long left_count = min_ll(run_size, n - position);
        long long right_count = min_ll(run_size, n - position - left_count);

        seek_int(left_file, position);
        seek_int(right_file, position + left_count);
        merge_runs(left_file, right_file, to, left_count, right_count);
        position += left_count + right_count;
    }

    fclose(left_file);
    fclose(right_file);
    fclose(to);
    return 1;
}

void print_result(FILE *out, const char *file_name, long long n) 
{
    FILE *result = fopen(file_name, "rb");

    if (result == NULL) 
    {
        return;
    }

    for (long long i = 0; i < n; ++i) 
    {
        int value;

        if (fread(&value, sizeof(int), 1, result) != 1) 
        {
            break;
        }

        if (i > 0) 
        {
            fprintf(out, " ");
        }

        fprintf(out, "%d", value);
    }

    fprintf(out, "\n");
    fclose(result);
}

int main() 
{
    FILE *in = fopen("input.txt", "r");
    FILE *out = fopen("output.txt", "w");
    long long n;
    long long run_size = CHUNK_SIZE;
    const char *from_name = "temp_a.bin";
    const char *to_name = "temp_b.bin";
    int *buffer;

    if (in == NULL || out == NULL) 
    {
        return 1;
    }

    if (fscanf(in, "%lld", &n) != 1) 
    {
        fclose(in);
        fclose(out);
        return 1;
    }

    buffer = (int *)malloc(CHUNK_SIZE * sizeof(int));

    if (buffer == NULL) 
    {
        fclose(in);
        fclose(out);
        return 1;
    }

    if (!create_sorted_runs(in, from_name, n, buffer)) 
    {
        free(buffer);
        fclose(in);
        fclose(out);
        return 1;
    }

    free(buffer);
    fclose(in);

    while (run_size < n) 
    {
        const char *temp_name;

        if (!merge_file(from_name, to_name, n, run_size)) 
        {
            fclose(out);
            return 1;
        }

        run_size *= 2;
        temp_name = from_name;
        from_name = to_name;
        to_name = temp_name;
    }

    print_result(out, from_name, n);
    fclose(out);
    remove("temp_a.bin");
    remove("temp_b.bin");
    return 0;
}
