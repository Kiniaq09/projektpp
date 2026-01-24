#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "artefakt.h"

static void bezpieczneWejscie(char *bufor, int dlugosc) {
    fgets(bufor, dlugosc, stdin);
    bufor[strcspn(bufor, "\n")] = 0;
}

Artefakt* dodajArtefakt(Artefakt *glowa) {
    Artefakt *nowy = malloc(sizeof(Artefakt));
    if (!nowy) return glowa;

    printf("Nazwa artefaktu (unikalna): ");
    bezpieczneWejscie(nowy->nazwa, DL_NAZWA);

    Artefakt *tmp = glowa;
    while (tmp) {
        if (strcmp(tmp->nazwa, nowy->nazwa) == 0) {
            printf("Blad: taka nazwa juz istnieje!\n");
            free(nowy);
            return glowa;
        }
        tmp = tmp->nastepny;
    }

    printf("Pochodzenie: ");
    bezpieczneWejscie(nowy->pochodzenie, DL_POCHODZENIE);
    printf("Cywilizacja: ");
    bezpieczneWejscie(nowy->cywilizacja, DL_CYWILIZACJA);

    int ok;
    do {
        printf("Poziom zagrozenia (0-10): ");
        ok = scanf("%d", &nowy->poziomZagrozenia);
        while (getchar() != '\n');
    } while (ok != 1 || nowy->poziomZagrozenia < 0 || nowy->poziomZagrozenia > 10);

    do {
        printf("Rok odkrycia: ");
        ok = scanf("%d", &nowy->rokOdkrycia);
        while (getchar() != '\n');
    } while (ok != 1);

    printf("Status: ");
    bezpieczneWejscie(nowy->status, DL_STATUS);

    nowy->nastepny = glowa;
    return nowy;
}

Artefakt* usunArtefakt(Artefakt *glowa) {
    char nazwa[DL_NAZWA];
    printf("Podaj nazwe artefaktu do usuniecia: ");
    bezpieczneWejscie(nazwa, DL_NAZWA);

    Artefakt *akt = glowa, *pop = NULL;
    while (akt) {
        if (strcmp(akt->nazwa, nazwa) == 0) {
            if (akt->poziomZagrozenia >= 8) {
                printf("Nie mozna usunac: artefakt zbyt niebezpieczny (Zagrozenie: %d)!\n", akt->poziomZagrozenia);
                return glowa;
            }
            if (pop) pop->nastepny = akt->nastepny;
            else glowa = akt->nastepny;
            free(akt);
            printf("Artefakt usuniety.\n");
            return glowa;
        }
        pop = akt;
        akt = akt->nastepny;
    }
    printf("Nie znaleziono artefaktu.\n");
    return glowa;
}

void edytujArtefakt(Artefakt *glowa) {
    char nazwa[DL_NAZWA];
    printf("Podaj nazwe artefaktu do edycji: ");
    bezpieczneWejscie(nazwa, DL_NAZWA);

    while (glowa) {
        if (strcmp(glowa->nazwa, nazwa) == 0) {
            printf("Nowe pochodzenie: ");
            bezpieczneWejscie(glowa->pochodzenie, DL_POCHODZENIE);
            printf("Nowa cywilizacja: ");
            bezpieczneWejscie(glowa->cywilizacja, DL_CYWILIZACJA);
            int ok;
            do {
                printf("Nowy poziom zagrozenia (0-10): ");
                ok = scanf("%d", &glowa->poziomZagrozenia);
                while (getchar() != '\n');
            } while (ok != 1 || glowa->poziomZagrozenia < 0 || glowa->poziomZagrozenia > 10);
            printf("Nowy status: ");
            bezpieczneWejscie(glowa->status, DL_STATUS);
            printf("Dane zaktualizowane.\n");
            return;
        }
        glowa = glowa->nastepny;
    }
    printf("Nie znaleziono.\n");
}

void wyswietlArtefakty(Artefakt *glowa) {
    if (!glowa) {
        printf("Brak artefaktow w bazie.\n");
        return;
    }
    while (glowa) {
        printf("\n--- ARTEFAKT: %s ---\nPochodzenie: %s | Cywilizacja: %s\nZagrozenie: %d | Rok: %d | Status: %s\n",
               glowa->nazwa, glowa->pochodzenie, glowa->cywilizacja,
               glowa->poziomZagrozenia, glowa->rokOdkrycia, glowa->status);
        glowa = glowa->nastepny;
    }
}

void szukajArtefaktow(Artefakt *glowa) {
    int wybor;
    printf("1. Szukaj po nazwie (prefiks)\n2. Szukaj po poziomie zagrozenia\nWybor: ");
    scanf("%d", &wybor);
    while (getchar() != '\n');

    if (wybor == 1) {
        char prefiks[DL_NAZWA];
        printf("Podaj poczatek nazwy: ");
        bezpieczneWejscie(prefiks, DL_NAZWA);
        while (glowa) {
            if (strncmp(glowa->nazwa, prefiks, strlen(prefiks)) == 0) {
                printf("Znaleziono: %s (Status: %s)\n", glowa->nazwa, glowa->status);
            }
            glowa = glowa->nastepny;
        }
    } else if (wybor == 2) {
        int poziom;
        printf("Podaj poziom zagrozenia: ");
        scanf("%d", &poziom);
        while (getchar() != '\n');
        while (glowa) {
            if (glowa->poziomZagrozenia == poziom) {
                printf("Znaleziono: %s (Rok: %d)\n", glowa->nazwa, glowa->rokOdkrycia);
            }
            glowa = glowa->nastepny;
        }
    }
}

Artefakt* sortujPoNazwie(Artefakt *glowa) {
    if (!glowa || !glowa->nastepny) return glowa;
    Artefakt *posortowana = NULL;
    while (glowa) {
        Artefakt *biezacy = glowa;
        glowa = glowa->nastepny;
        if (!posortowana || strcmp(biezacy->nazwa, posortowana->nazwa) < 0) {
            biezacy->nastepny = posortowana;
            posortowana = biezacy;
        } else {
            Artefakt *tmp = posortowana;
            while (tmp->nastepny && strcmp(tmp->nastepny->nazwa, biezacy->nazwa) < 0)
                tmp = tmp->nastepny;
            biezacy->nastepny = tmp->nastepny;
            tmp->nastepny = biezacy;
        }
    }
    return posortowana;
}

Artefakt* sortujPoZagrozeniu(Artefakt *glowa) {
    if (!glowa || !glowa->nastepny) return glowa;
    Artefakt *posortowana = NULL;
    while (glowa) {
        Artefakt *biezacy = glowa;
        glowa = glowa->nastepny;
        if (!posortowana || biezacy->poziomZagrozenia < posortowana->poziomZagrozenia) {
            biezacy->nastepny = posortowana;
            posortowana = biezacy;
        } else {
            Artefakt *tmp = posortowana;
            while (tmp->nastepny && tmp->nastepny->poziomZagrozenia < biezacy->poziomZagrozenia)
                tmp = tmp->nastepny;
            biezacy->nastepny = tmp->nastepny;
            tmp->nastepny = biezacy;
        }
    }
    return posortowana;
}

void zwolnijPamiec(Artefakt *glowa) {
    while (glowa) {
        Artefakt *tmp = glowa;
        glowa = glowa->nastepny;
        free(tmp);
    }
}


Artefakt* usunWieleArtefaktow(Artefakt *glowa, char *statusDoUsuniecia) {
    Artefakt *akt = glowa, *pop = NULL;
    int licznik = 0;
    while (akt) {
        if (strcmp(akt->status, statusDoUsuniecia) == 0) {
            if (akt->poziomZagrozenia >= 8) {
                printf("Pominieto %s (Zagrozenie %d >= 8)\n", akt->nazwa, akt->poziomZagrozenia);
                pop = akt;
                akt = akt->nastepny;
            } else {
                Artefakt *doUsuniecia = akt;
                if (pop) pop->nastepny = akt->nastepny;
                else glowa = akt->nastepny;
                akt = akt->nastepny;
                free(doUsuniecia);
                licznik++;
            }
        } else {
            pop = akt;
            akt = akt->nastepny;
        }
    }
    printf("Usunieto masowo %d obiektow o statusie: %s\n", licznik, statusDoUsuniecia);
    return glowa;
}