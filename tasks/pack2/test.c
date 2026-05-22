#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

typedef enum 
{
    OP_UNKNOWN,
    OP_ADD,
    OP_SUB,
    OP_MUL
} OT;

int main(int argc, char *argv[]) 
{
    long long a, b, res;
    long long mod = -1;
    char *op_str;
    OT op = OP_UNKNOWN;
    if (argc <= 1) 
    {
        fprintf(stderr, "No parameters specified.\n");
        return 13;
    }
    if (argc >= 6 && strcmp(argv[1], "-m") == 0) 
    {
        mod = atoll(argv[2]);
        op_str = argv[3];
        a = atoll(argv[4]);
        b = atoll(argv[5]);

        if (strcmp(op_str, "add") == 0) op = OP_ADD;
        else if (strcmp(op_str, "sub") == 0) op = OP_SUB;
        else if (strcmp(op_str, "mul") == 0) op = OP_MUL;

        switch (op) 
        {
            case OP_ADD: res = ((a + b) % mod + mod) % mod; break;
            case OP_SUB: res = ((a - b) % mod + mod) % mod; break;
            case OP_MUL: res = ((a * b) % mod + mod) % mod; break;
            default: fprintf(stderr, "No parameters specified.\n"); return 13;
        }
        fprintf(stdout, "%lld\n", res);

    } else if (argc >= 6 && strcmp(argv[argc - 2], "-m") == 0) 
    {
        mod = atoll(argv[argc - 1]);
        op_str = argv[1];
        a = atoll(argv[2]);
        b = atoll(argv[3]);

        if (strcmp(op_str, "add") == 0) op = OP_ADD;
        else if (strcmp(op_str, "sub") == 0) op = OP_SUB;
        else if (strcmp(op_str, "mul") == 0) op = OP_MUL;

        switch (op) 
        {
            case OP_ADD: res = ((a + b) % mod + mod) % mod; break;
            case OP_SUB: res = ((a - b) % mod + mod) % mod; break;
            case OP_MUL: res = ((a * b) % mod + mod) % mod; break;
            default: fprintf(stderr, "No parameters specified.\n"); return 13;
        }
        fprintf(stdout, "%lld\n", res);

    } else if (argc == 4) 
    {
        op_str = argv[1];
        a = atoll(argv[2]);
        b = atoll(argv[3]);

        if (strcmp(op_str, "add") == 0) op = OP_ADD;
        else if (strcmp(op_str, "sub") == 0) op = OP_SUB;
        else if (strcmp(op_str, "mul") == 0) op = OP_MUL;

        switch (op) 
        {
            case OP_ADD: res = (a + b); break;
            case OP_SUB: res = (a - b); break;
            case OP_MUL: res = (a * b); break;
            default: fprintf(stderr, "No parameters specified.\n"); return 13;
        }
        fprintf(stdout, "%lld\n", res);

    } else 
    {
        fprintf(stderr, "No parameters specified.\n");
        return 13;
    }

    return 0;
}