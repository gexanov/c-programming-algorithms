#include <stdio.h>

#define INPUT_BUFFER_SIZE 65536
#define OUTPUT_BUFFER_SIZE 65536

char input_buffer[INPUT_BUFFER_SIZE];
char output_buffer[OUTPUT_BUFFER_SIZE];
int input_position = 0;
int input_length = 0;
int output_position = 0;
FILE *input_file;
FILE *output_file;

int read_char() 
{
    if (input_position >= input_length) 
    {
        input_length = (int)fread(input_buffer, 1, INPUT_BUFFER_SIZE, input_file);
        input_position = 0;

        if (input_length == 0) 
        {
            return EOF;
        }
    }

    return input_buffer[input_position++];
}

int is_space(int c) 
{
    return c == ' ' || c == '\n' || c == '\r' || c == '\t';
}

int read_operation() 
{
    int c = read_char();

    while (is_space(c)) 
    {
        c = read_char();
    }

    if (c == 't') 
    {
        while (!is_space(c) && c != EOF) 
        {
            c = read_char();
        }

        return '?';
    }

    return c;
}

long long read_long_long() 
{
    int c = read_char();
    int sign = 1;
    long long value = 0;

    while (is_space(c)) 
    {
        c = read_char();
    }

    if (c == '-') 
    {
        sign = -1;
        c = read_char();
    }

    while (c >= '0' && c <= '9') 
    {
        value = value * 10 + c - '0';
        c = read_char();
    }

    return value * sign;
}

void flush_output() 
{
    if (output_position > 0) 
    {
        fwrite(output_buffer, 1, output_position, output_file);
        output_position = 0;
    }
}

void write_char_fast(char c) 
{
    if (output_position == OUTPUT_BUFFER_SIZE) 
    {
        flush_output();
    }

    output_buffer[output_position++] = c;
}

void write_int(int value) 
{
    char digits[16];
    int count = 0;

    if (value == 0) 
    {
        write_char_fast('0');
        write_char_fast('\n');
        return;
    }

    if (value < 0) 
    {
        write_char_fast('-');
        value = -value;
    }

    while (value > 0) 
    {
        digits[count++] = (char)('0' + value % 10);
        value /= 10;
    }

    while (count > 0) 
    {
        write_char_fast(digits[--count]);
    }

    write_char_fast('\n');
}

int seek_value(FILE *file, long long index) 
{
    return fseek(file, (long)(index * (long long)sizeof(int)), SEEK_SET);
}

int move_stack(FILE *stack, long long *file_position, int *file_mode, long long index, int mode) 
{
    if (*file_position != index || *file_mode != mode) 
    {
        if (seek_value(stack, index) != 0) 
        {
            return 0;
        }

        *file_position = index;
        *file_mode = mode;
    }

    return 1;
}

int main() 
{
    FILE *stack = fopen("temp_stack.bin", "w+b");
    long long q;
    long long size = 0;
    long long file_position = 0;
    int file_mode = 0;
    int top_value = 0;

    input_file = fopen("input.txt", "rb");
    output_file = fopen("output.txt", "wb");

    if (input_file == NULL || output_file == NULL || stack == NULL) 
    {
        return 1;
    }

    q = read_long_long();

    for (long long i = 0; i < q; ++i) 
    {
        int operation = read_operation();

        if (operation == '+') 
        {
            int x = (int)read_long_long();

            if (!move_stack(stack, &file_position, &file_mode, size, 1)) 
            {
                break;
            }

            fwrite(&x, sizeof(int), 1, stack);
            ++file_position;
            top_value = x;
            ++size;
        }
        else if (operation == '-') 
        {
            if (size > 0) 
            {
                write_int(top_value);
                --size;

                if (size > 0) 
                {
                    if (!move_stack(stack, &file_position, &file_mode, size - 1, 2)) 
                    {
                        break;
                    }

                    fread(&top_value, sizeof(int), 1, stack);
                    ++file_position;
                }
            }
        }
        else if (operation == '?') 
        {
            if (size > 0) 
            {
                write_int(top_value);
            }
        }
    }

    flush_output();
    fclose(input_file);
    fclose(output_file);
    fclose(stack);
    remove("temp_stack.bin");
    return 0;
}
