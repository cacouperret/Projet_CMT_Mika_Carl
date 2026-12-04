#include <stdio.h>

#define TO_READ 6   /* 1 years + 5 SSP scenarios */

int main(void)
{
    double a, b, v[TO_READ];
    char line[512];
    int n = 0;

    /* 1. Read a and b from .m file */
    FILE *fab = fopen("w_ab.csv", "r");
    if (fab == NULL || fscanf(fab, "%lf,%lf", &a, &b) != 2) {
        printf("Error : w_ab.csv missing\n");
        return 1;
    }
    fclose(fab);
    printf("Parameters read : a = %.4f, b = %.4f\n", a, b);

    /* 2. Read input .csv file */
    FILE *fin  = fopen("omegas.csv", "r");
    FILE *fout = fopen("Gs.csv", "w");
    if (fin == NULL || fout == NULL) {
        printf("Error : unable to open omegas.csv or to create Gs.csv\n");
        return 1;
    }

    /* Write results in a .csv file with G = a * omega + b */
    while (fgets(line, sizeof line, fin) != NULL) {
        if (sscanf(line, "%lf,%lf,%lf,%lf,%lf,%lf",
                   &v[0], &v[1], &v[2], &v[3], &v[4], &v[5]) != TO_READ)
            continue;                              /* In order to skip header */

        fprintf(fout, "%g", v[0]);                 /* Column 1 : years */
        for (int s = 1; s < TO_READ; s++)
            fprintf(fout, ",%.4f", a * v[s] + b);  /* G for each scenario */
        fprintf(fout, "\n");
        n++;
    }

    fclose(fin);
    fclose(fout);
    printf("%d lines written in Gs.csv\n", n);
    return 0;
}