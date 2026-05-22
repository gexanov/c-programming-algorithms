#include <stdio.h>

int main() 
{
    FILE *in = fopen("input.txt", "r");
    FILE *out = fopen("output.txt", "w");
    long long n, x;


    if (fscanf(in, "%lld %lld", &n, &x) != 2) 
    {
        fclose(in);
        fclose(out);
        return 1;
    }

    for (long long i = 0; i < n; ++i) 
    {
        long long a;

        if (fscanf(in, "%lld", &a) != 1) 
        {
            break;
        }

        if (a == x) 
        {
            fprintf(out, "YES %lld\n", i);
            fclose(in);
            fclose(out);
            return 0;
        }

        if (a > x) 
        {
            fprintf(out, "NO\n");
            fclose(in);
            fclose(out);
            return 0;
        }
    }

    fprintf(out, "NO\n");
    fclose(in);
    fclose(out);
    return 0;
}
