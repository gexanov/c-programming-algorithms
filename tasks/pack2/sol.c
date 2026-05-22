#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
int main(int argc, char *argv[]) {
    long long a, b;
    long long mod = -1;
    char *operation;
    if (argc <= 1){
        fprintf(stderr, "No parameters specified.\n");
        return 13;
    }
    if (argc >= 6 && strcmp(argv[1], "-m") == 0) {
        mod = atoll(argv[2]);
        operation = argv[3];
        a = atoll(argv[4]); // string to ll
        b = atoll(argv[5]);
        if (strcmp(operation, "add") == 0){
            long long  res = ((a + b) % mod + mod) % mod;
            fprintf(stdout, "%lld\n" , res);
        }else if (strcmp(operation, "sub") == 0){
            long long  res = ((a-b)%mod+mod) % mod;
            fprintf(stdout, "%lld\n" , res);
        }else if (strcmp(operation, "mul") == 0){
            long long  res = ((a*b)%mod+mod) % mod;
            fprintf(stdout, "%lld\n" , res);
        } else{
            fprintf(stderr, "No parameters specified.\n");
            return 13;
        }

    } else if(argc >= 6 && strcmp(argv[argc - 2], "-m") == 0){
        mod = atoll(argv[argc - 1]);
        operation = argv[1];
        a = atoll(argv[2]); 
        b = atoll(argv[3]);
        if (strcmp(operation, "add") == 0){
            long long  res = ((a + b) % mod + mod) % mod;;
            fprintf(stdout, "%lld\n" , res);
        }else if (strcmp(operation, "sub") == 0){
            long long  res = ((a-b)%mod+mod) % mod;
            fprintf(stdout, "%lld\n" , res);
        }else if (strcmp(operation, "mul") == 0){
            long long  res = ((a*b)%mod+mod) % mod;
            fprintf(stdout, "%lld\n" , res);
        }else{
            fprintf(stderr, "No parameters specified.\n");
            return 13;
        }
    } else if(argc == 4){
        operation = argv[1];
        a = atoll(argv[2]); 
        b = atoll(argv[3]);
        if (strcmp(operation, "add") == 0){
            long long  res = (a + b);
            fprintf(stdout, "%lld\n" , res);
        }else if (strcmp(operation, "sub") == 0){
            long long  res = (a-b);
            fprintf(stdout, "%lld\n" , res);
        }else if (strcmp(operation, "mul") == 0){
            long long  res = (a*b);
            fprintf(stdout, "%lld\n" , res);
        }else{
            fprintf(stderr, "No parameters specified.\n");
            return 13;
        }
    }else {
        fprintf(stderr, "No parameters specified.\n");
        return 13;
    }
    return 0;
}