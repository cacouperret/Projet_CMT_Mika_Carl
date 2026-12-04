#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define N  36   /* nombre max de lignes (dates)      */
#define NS 5    /* nombre de scenarios SSP1 ... SSP5 */

/* Parametres de la loi de calcification G = a*omega + b.
 * ATTENTION : valeurs PAR DEFAUT a remplacer par celles de votre source. */
#define PARAM_A 57.75 
#define PARAM_B -143.31

/* Step 1 : G = a*omega + b */
double G_from_omega(double a, double b, double omega)
{
    return a * omega + b;
}

int main(void)
{
    char   dates[N][32];    /* colonne 1 : dates (texte)        */
    double omega[NS][N];    /* omega[s][i] : scenario s, ligne i */
    double G    [NS][N];    /* resultat : calcification          */

    char line[512];
    int i, s, n = 0;

    /* 1. Lire omegas.csv : colonne 1 = date, colonnes 2-6 = Omega_ar */
    FILE *fin = fopen("omegas.csv", "r");
    if (fin == NULL) {
        printf("Erreur : impossible d'ouvrir omegas.csv\n");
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
            omega[s][n] = vals[s];
        n++;
    }
    fclose(fin);

    /* 2. Calculer G pour chaque scenario */
    for (s = 0; s < NS; s++)
        for (i = 0; i < n; i++)
            G[s][i] = G_from_omega(PARAM_A, PARAM_B, omega[s][i]);

    /* 3. Ecrire Gs.csv : n lignes x 6 colonnes, sans en-tete */
    FILE *fout = fopen("Gs.csv", "w");
    if (fout == NULL) {
        printf("Erreur : impossible de creer Gs.csv\n");
        return 1;
    }
    for (i = 0; i < n; i++) {
        fprintf(fout, "%s", dates[i]);
        for (s = 0; s < NS; s++)
            fprintf(fout, ",%.4f", G[s][i]);
        fprintf(fout, "\n");
    }
    fclose(fout);

    printf("%d lignes x %d colonnes ecrites dans Gs.csv\n", n, NS + 1);
    return 0;
}