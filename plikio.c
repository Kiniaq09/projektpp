#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "plikio.h"

Artefakt* wczytajZPliku(const char *nazwaPliku) {
    FILE *plik = fopen(nazwaPliku, "r");
    if (!plik) {
        printf("Nie mozna otworzyc pliku.\n");
        return NULL;
    }

    Artefakt *head = NULL;

    while (!feof(plik)) {
        Artefakt *a = malloc(sizeof(Artefakt));

        if (fscanf(plik, "%99[^;];%99[^;];%99[^;];%d;%d;%49[^\n]\n",
                   a->nazwa, a->pochodzenie, a->cywilizacja,
                   &a->poziomZagrozenia, &a->rokOdkrycia, a->status) == 6) {

            a->nastepny = head;
            head = a;
        } else {
            free(a);
        }
    }

    fclose(plik);
    return head;
}

void zapiszDoPliku(const char *nazwaPliku, Artefakt *head) {
    FILE *plik = fopen(nazwaPliku, "w");
    if (!plik) {
        printf("Nie mozna zapisac do pliku.\n");
        return;
    }

    while (head) {
        fprintf(plik, "%s;%s;%s;%d;%d;%s\n",
                head->nazwa, head->pochodzenie, head->cywilizacja,
                head->poziomZagrozenia, head->rokOdkrycia, head->status);
        head = head->nastepny;
    }

    fclose(plik);
    printf("Dane zapisane do pliku.\n");
}
