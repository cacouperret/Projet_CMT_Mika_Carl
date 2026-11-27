/*
 * main.c
 * Lit un CSV (colonne 1 : date, colonne 2 : pCO2 en atm), calcule
 * [CO3^2-] et Omega_aragonite pour toutes les lignes, ecrit results.csv.
 *
 * Usage : ./carb [input.csv] [results.csv]
 *   par defaut : input.csv -> results.csv
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pCO2_to_omega_ar.h"

#define LINE_LEN 512
#define DATE_LEN 64

/* Lit le CSV. Separateur accepte : ',' ';' ou tabulation.
 * Les lignes dont la 2e colonne n'est pas un nombre (en-tete) sont ignorees.
 * Retourne le nombre de lignes lues, ou -1 en cas d'erreur.
 * Les tableaux *dates et *pco2 sont alloues ici (a liberer avec free). */
static int read_csv(const char *path, char (**dates)[DATE_LEN], double **pco2)
{
    FILE *f = fopen(path, "r");
    char line[LINE_LEN];
    int n = 0, cap = 64;

    if (!f) {
        fprintf(stderr, "Erreur : impossible d'ouvrir '%s'\n", path);
        return -1;
    }

    *dates = malloc(cap * sizeof **dates);
    *pco2  = malloc(cap * sizeof **pco2);
    if (!*dates || !*pco2) { fclose(f); return -1; }

    while (fgets(line, sizeof line, f)) {
        char *sep, *val, *end;
        double v;

        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0') continue;               /* ligne vide */

        sep = strpbrk(line, ",;\t");
        if (!sep) continue;                          /* pas de 2e colonne */
        *sep = '\0';
        val = sep + 1;

        /* virgule decimale (ex. 4,27e-4 avec separateur ';') */
        for (end = val; *end; end++)
            if (*end == ',') *end = '.';

        v = strtod(val, &end);
        if (end == val) continue;                    /* en-tete : on saute */

        if (n == cap) {
            cap *= 2;
            *dates = realloc(*dates, cap * sizeof **dates);
            *pco2  = realloc(*pco2,  cap * sizeof **pco2);
            if (!*dates || !*pco2) { fclose(f); return -1; }
        }
        snprintf((*dates)[n], DATE_LEN, "%s", line);
        (*pco2)[n] = v;
        n++;
    }
    fclose(f);
    return n;
}

static int write_csv(const char *path, char (*dates)[DATE_LEN],
                     const double *pco2, const double *co3,
                     const double *omega, int n)
{
    int i;
    FILE *f = fopen(path, "w");
    if (!f) {
        fprintf(stderr, "Erreur : impossible d'ecrire '%s'\n", path);
        return -1;
    }
    fprintf(f, "date,pCO2_atm,CO3_mol_per_kg,Omega_ar\n");
    for (i = 0; i < n; i++)
        fprintf(f, "%s,%.9g,%.9e,%.6f\n", dates[i], pco2[i], co3[i], omega[i]);
    fclose(f);
    return 0;
}

int main(int argc, char **argv)
{
    const char *in_path  = (argc > 1) ? argv[1] : "input.csv";
    const char *out_path = (argc > 2) ? argv[2] : "results.csv";

    carb_params p = carb_default_params();
    char (*dates)[DATE_LEN] = NULL;
    double *pco2 = NULL, *co3 = NULL, *omega = NULL;
    int i, n, status = 1;

    n = read_csv(in_path, &dates, &pco2);
    if (n <= 0) {
        fprintf(stderr, "Aucune donnee lue dans '%s'\n", in_path);
        goto end;
    }

    /* la bibliotheque attend des atm : avertir si ca ressemble a des ppm/uatm */
    for (i = 0; i < n; i++)
        if (pco2[i] > 1.0) {
            fprintf(stderr, "Attention : pCO2 = %g (ligne %d) semble etre en "
                            "uatm/ppm, mais des atm sont attendues.\n",
                    pco2[i], i + 1);
            break;
        }

    co3   = malloc(n * sizeof *co3);
    omega = malloc(n * sizeof *omega);
    if (!co3 || !omega) goto end;

    carb_batch(&p, pco2, n, co3, omega);      /* calcul sur tout le tableau */

    if (write_csv(out_path, dates, pco2, co3, omega, n) == 0) {
        printf("%d lignes traitees -> %s\n", n, out_path);
        status = 0;
    }

end:
    free(dates); free(pco2); free(co3); free(omega);
    return status;
}
