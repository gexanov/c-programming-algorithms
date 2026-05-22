#include <stdio.h>
#include <string.h>

int main()
{

    FILE *in = fopen("input.txt", "r");
    FILE *out = fopen("output.txt", "w");

    if (in == NULL || out == NULL) 
    {
        return 1; 
    }

    char line[101]; 
    if (fgets(line, sizeof(line), in) != NULL) 
    {

        line[strcspn(line, "\r\n")] = '\0';
        int in_param = 0;
        int in_quotes = 0;
        int i = 0;
        while (line[i] != '\0') {

            if (line[i] == ' ' && !in_param) {
                i++;
                continue;
            }

            if (line[i] == '"') {
                if (!in_param) { 
                    in_param = 1;
                    in_quotes = 1;
                    fprintf(out, "[");
                } else { 
                    fprintf(out, "]\n");
                    in_param = 0;
                    in_quotes = 0;
                }
            } 
          
            else if (line[i] == ' ' && !in_quotes) {
                if (in_param) {
                    fprintf(out, "]\n");
                    in_param = 0;
                }
            }
           
            else {
                if (!in_param) {
                    fprintf(out, "[");
                    in_param = 1;
                }
                fputc(line[i], out);
            }
            i++;
        }

        if (in_param) {
            fprintf(out, "]\n");
        }
    }

    fclose(in);
    fclose(out);
    return 0;
}