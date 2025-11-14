#include <stdio.h>
#include <stdlib.h>

void inicio(FILE *fp, int n)
{
    int c, i = 0;
    while ((c = fgetc(fp)) != EOF) {
        if (c == '\n') {
            putchar('\n');
            i = 0;
        } else if (i < n) {
            putchar(c);
            i++;
        }
    }
}

int main(int argc, char *argv[])
{
    int n = 30;
    FILE *fp;

    if (argc > 1 && argv[1][0] == '-') {
        n = atoi(argv[1] + 1);
        argv++;
        argc--;
    }

    if (argc == 1) {
        inicio(stdin, n);
    } else {
        while (--argc > 0) {
            argv++;
            fp = fopen(*argv, "r");
            if (fp == NULL) {
                fprintf(stderr, "inicio: no se puede abrir %s\n", *argv);
                return 1;
            }
            inicio(fp, n);
            fclose(fp);
        }
    }
    return 0;
}
