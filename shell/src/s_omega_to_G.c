#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define N  36   /* nombre max de lignes (dates)      */
#define NS 5    /* nombre de scenarios SSP1 ... SSP5 */

/* Step 1 : G = a*omega + b */
double G_from_omega(double a, double b, double omega)
{
    return a * omega + b;
}

int main(void)
{
    char   dates[N][32];
    double omega[NS][N];
    double G    [NS][N];
    double a, b;

    char line[512];
    int i, s, n = 0;

    /* 0. Lire a et b depuis s_ab.csv (ecrit par Summervibes_ab_from_dataset.m) */
    FILE *fsab = fopen("s_ab.csv", "r");
    if (fsab == NULL) {
        printf("Erreur : impossible d'ouvrir s_ab.csv\n");
        return 1;
    }
    if (fscanf(fsab, "%lf,%lf", &a, &b) != 2) {
        printf("Erreur : s_ab.csv mal forme (attendu : a,b)\n");
        fclose(fsab);
        return 1;
    }
    fclose(fsab);
    printf("Parametres lus : a = %.4f, b = %.4f\n", a, b);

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
            G[s][i] = G_from_omega(a, b, omega[s][i]);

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