#include <stdio.h>
#include <string.h>
#include "pCO2_to_omega_ar.h"

#define N 36

int main(void)
{
    carb_params p = carb_default_params();

    char   dates[N][32];   /* les 36 dates (texte)   */
    double pco2[N];        /* les 36 valeurs de pCO2 */
    double co3[N];         /* calcule mais pas ecrit */
    double omega[N];       /* resultat qui nous interesse */

    char line[256];
    int i, n = 0;

    /* 1. Lire input.csv : colonne 1 = date, colonne 2 = pCO2 (en ppm) */
    FILE *fin = fopen("input.csv", "r");
    if (fin == NULL) {
        printf("Erreur : impossible d'ouvrir input.csv\n");
        return 1;
    }
    while (n < N && fgets(line, sizeof line, fin) != NULL) {
        char *virgule = strchr(line, ',');
        if (virgule == NULL) continue;           /* ligne sans virgule : on saute */
        *virgule = '\0';                         /* coupe la ligne en deux */
        if (sscanf(virgule + 1, "%lf", &pco2[n]) != 1)
            continue;                            /* pas un nombre (en-tete) : on saute */
        pco2[n] = pco2[n] / 1.0e6;               /* ppm -> atm */
        snprintf(dates[n], sizeof dates[n], "%.31s", line);
        n++;
    }
    fclose(fin);

    /* 2. Calculer Omega pour toutes les valeurs d'un coup */
    carb_batch(&p, pco2, n, co3, omega);

    /* 3. Ecrire results.csv */
    FILE *fout = fopen("results.csv", "w");
    if (fout == NULL) {
        printf("Erreur : impossible de creer results.csv\n");
        return 1;
    }
    fprintf(fout, "date,Omega_ar\n");
    for (i = 0; i < n; i++) {
        fprintf(fout, "%s,%.4f\n", dates[i], omega[i]);
    }
    fclose(fout);

    printf("%d valeurs ecrites dans results.csv\n", n);
    return 0;
}