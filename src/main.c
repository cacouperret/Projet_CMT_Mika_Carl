#include <stdio.h>
#include "pCO2_to_omega.h"

#define TO_READ 6   /* 1 year + 5 SSP scenarios */

int main(void)
{
    carb_params p = carb_default_params();
    double v[TO_READ];
    char line[512];
    int n = 0;

    FILE *fin  = fopen("pCO2s.csv", "r");
    FILE *fout = fopen("omegas.csv", "w");
    if (fin == NULL || fout == NULL) {
        printf("Error: unable to open pCO2s.csv or to create omegas.csv\n");
        return 1;
    }

    while (fgets(line, sizeof line, fin) != NULL) {
        if (sscanf(line, "%lf,%lf,%lf,%lf,%lf,%lf",
                   &v[0], &v[1], &v[2], &v[3], &v[4], &v[5]) != TO_READ)
            continue;                                   /* header or incomplete line */

        fprintf(fout, "%g", v[0]);                      /* year */
        for (int s = 1; s < TO_READ; s++)
            fprintf(fout, ",%.4f", pco2_to_omega(&p, v[s] / 1.0e6));  /* ppm -> atm */
        fprintf(fout, "\n");
        n++;
    }

    fclose(fin);
    fclose(fout);
    printf("%d lines written in omegas.csv\n", n);
    return 0;
}