#include <stdio.h>
#include <string.h>

#define N 36

/* Parametres de la loi de calcification G = a*omega + b.
 * ATTENTION : valeurs PAR DEFAUT a remplacer par celles de votre source. */
#define PARAM_A 17.00
#define PARAM_B -68.34

/* Step 1 : G = a*omega + b */
double G_from_omega(double a, double b, double omega)
{
    return a * omega + b;
}

int main(void)
{
    char   dates[N][32];   /* les 36 dates (texte)        */
    double omega[N];       /* les 36 valeurs de Omega_ar  */
    double G[N];           /* resultat : calcification    */

    char line[256];
    int i, n = 0;

    /* 1. Lire results.csv : colonne 1 = date, colonne 2 = Omega_ar */
    FILE *fin = fopen("results.csv", "r");
    if (fin == NULL) {
        printf("Erreur : impossible d'ouvrir results.csv\n");
        return 1;
    }
    while (n < N && fgets(line, sizeof line, fin) != NULL) {
        char *virgule = strchr(line, ',');
        if (virgule == NULL) continue;           /* ligne sans virgule : on saute */
        *virgule = '\0';                         /* coupe la ligne en deux */
        if (sscanf(virgule + 1, "%lf", &omega[n]) != 1)
            continue;                            /* pas un nombre (en-tete) : on saute */
        snprintf(dates[n], sizeof dates[n], "%.31s", line);
        n++;
    }
    fclose(fin);

    /* 2. Calculer G pour toutes les valeurs */
    for (i = 0; i < n; i++)
        G[i] = G_from_omega(PARAM_A, PARAM_B, omega[i]);

    /* 3. Ecrire calcification.csv */
    FILE *fout = fopen("calcification.csv", "w");
    if (fout == NULL) {
        printf("Erreur : impossible de creer calcification.csv\n");
        return 1;
    }
    fprintf(fout, "date,G\n");
    for (i = 0; i < n; i++)
        fprintf(fout, "%s,%.4f\n", dates[i], G[i]);
    fclose(fout);

    printf("%d valeurs ecrites dans calcification.csv\n", n);
    return 0;
}