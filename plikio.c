#include <stdio.h>
#include <stdlib.h>
#include "plikio.h"

Artefakt* wczytajZPliku(const char *nazwaPliku) {
    FILE *plik = fopen(nazwaPliku, "r");
    if (!plik) {
        printf("Nie mozna otworzyc pliku.\n");
        return NULL;
    }

    Artefakt *glowa = NULL;

    while (1) {
        Artefakt *a = malloc(sizeof(Artefakt));
        if (!a) break;

        if (fscanf(plik, "%99[^;];%99[^;];%99[^;];%d;%d;%49[^\n]\n",
                   a->nazwa, a->pochodzenie, a->cywilizacja,
                   &a->poziomZagrozenia, &a->rokOdkrycia, a->status) != 6) {
            free(a);
            break;
        }

        a->nastepny = glowa;
        glowa = a;
    }

    fclose(plik);
    return glowa;
}

void zapiszDoPliku(const char *nazwaPliku, Artefakt *glowa) {
    FILE *plik = fopen(nazwaPliku, "w");
    if (!plik) {
        printf("Nie mozna zapisac do pliku.\n");
        return;
    }

    while (glowa) {
        fprintf(plik, "%s;%s;%s;%d;%d;%s\n",
                glowa->nazwa, glowa->pochodzenie, glowa->cywilizacja,
                glowa->poziomZagrozenia, glowa->rokOdkrycia, glowa->status);
        glowa = glowa->nastepny;
    }

    fclose(plik);
    printf("Dane zapisane do pliku.\n");
}
