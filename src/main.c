#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "pCO2_to_omega_ar.h"

#define N  36   /* nombre max de lignes (dates)            */
#define NS 5    /* nombre de scenarios SSP1 ... SSP5       */

int main(void)
{
    carb_params p = carb_default_params();

    char   dates[N][32];    /* colonne 1 : dates (texte)               */
    double pco2 [NS][N];    /* pco2 [s][i] : scenario s, ligne i (atm) */
    double co3  [NS][N];    /* calcule mais pas ecrit                  */
    double omega[NS][N];    /* resultat                                */

    char line[512];
    int i, s, n = 0;

    /* 1. Lire pCO2s.csv : colonne 1 = date, colonnes 2-6 = pCO2 (ppm) */
    FILE *fin = fopen("pCO2s.csv", "r");
    if (fin == NULL) {
        printf("Erreur : impossible d'ouvrir pCO2s.csv\n");
        return 1;
    }
    while (n < N && fgets(line, sizeof line, fin) != NULL) {
        double vals[NS];
        char *tok = strtok(line, ",\r\n");
        if (tok == NULL) continue;
        snprintf(dates[n], sizeof dates[n], "%.31s", tok);

        for (s = 0; s < NS; s++) {
            char *end;
            tok = strtok(NULL, ",\r\n");
            if (tok == NULL) break;
            vals[s] = strtod(tok, &end);
            if (end == tok) break;               /* pas un nombre (en-tete) */
        }
        if (s < NS) continue;                    /* ligne incomplete ou en-tete : on saute */

        for (s = 0; s < NS; s++)
            pco2[s][n] = vals[s] / 1.0e6;        /* ppm -> atm */
        n++;
    }
    fclose(fin);

    /* 2. Calculer Omega, un scenario (une colonne) a la fois */
    for (s = 0; s < NS; s++)
        carb_batch(&p, pco2[s], n, co3[s], omega[s]);

    /* 3. Ecrire omegas.csv : n lignes x 6 colonnes, sans en-tete */
    FILE *fout = fopen("omegas.csv", "w");
    if (fout == NULL) {
        printf("Erreur : impossible de creer omegas.csv\n");
        return 1;
    }
    for (i = 0; i < n; i++) {
        fprintf(fout, "%s", dates[i]);
        for (s = 0; s < NS; s++)
            fprintf(fout, ",%.4f", omega[s][i]);
        fprintf(fout, "\n");
    }
    fclose(fout);

    printf("%d lignes x %d colonnes ecrites dans omegas.csv\n", n, NS + 1);
    return 0;
}