#include <stdio.h>

#define TO_READ 6   /* 1 date + 5 SSP scenarios */

int main(void)
{
    double a, b, v[TO_READ];
    char line[512];
    int n = 0;

    /* 1. Read a and b from .m file */
    FILE *fab = fopen("s_ab.csv", "r");
    if (fab == NULL || fscanf(fab, "%lf,%lf", &a, &b) != 2) {
        printf("Error : s_ab.csv missing\n");
        return 1;
    }
    fclose(fab);
    printf("Parameters read : a = %.4f, b = %.4f\n", a, b);

    /* 2. Read input .csv file and write results a .csv file of G = a * omega + b */
    FILE *fin  = fopen("omegas.csv", "r");
    FILE *fout = fopen("Gs.csv", "w");
    if (fin == NULL || fout == NULL) {
        printf("Erreur : impossible d'ouvrir omegas.csv ou de creer Gs.csv\n");
        return 1;
    }

    while (fgets(line, sizeof line, fin) != NULL) {
        if (sscanf(line, "%lf,%lf,%lf,%lf,%lf,%lf",
                   &v[0], &v[1], &v[2], &v[3], &v[4], &v[5]) != TO_READ)
            continue;                              /* en-tete ou ligne incomplete */

        fprintf(fout, "%g", v[0]);                 /* colonne 1 : annee */
        for (int s = 1; s < TO_READ; s++)
            fprintf(fout, ",%.4f", a * v[s] + b);  /* G pour chaque scenario */
        fprintf(fout, "\n");
        n++;
    }

    fclose(fin);
    fclose(fout);
    printf("%d lignes ecrites dans Gs.csv\n", n);
    return 0;
}