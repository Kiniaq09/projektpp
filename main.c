#include <stdio.h>
#include <stdlib.h>
#include "artefakt.h"
#include "plikio.h"

int main(int argc, char *argv[]) {
    Artefakt *glowa = NULL;

    if (argc > 1) {
        glowa = wczytajZPliku(argv[1]);
    }

    int wybor;

    do {
        printf("\nGALAKTYCZNE ARCHIWUM ARTEFAKTOW\n");
        printf("1. Dodaj artefakt\n");
        printf("2. Usun artefakt\n");
        printf("3. Edytuj artefakt\n");
        printf("4. Wyswietl wszystkie artefakty\n");
        printf("5. Wyszukaj artefakty\n");
        printf("6. Sortuj po nazwie\n");
        printf("7. Sortuj po poziomie zagrozenia\n");
        printf("8. Zapisz do pliku\n");
        printf("0. Wyjscie\n");
        printf("Wybor: ");
        scanf("%d", &wybor);
        while (getchar() != '\n');

        switch (wybor) {
            case 1: glowa = dodajArtefakt(glowa); break;
            case 2: glowa = usunArtefakt(glowa); break;
            case 3: edytujArtefakt(glowa); break;
            case 4: wyswietlArtefakty(glowa); break;
            case 5: szukajArtefaktow(glowa); break;
            case 6: glowa = sortujPoNazwie(glowa); break;
            case 7: glowa = sortujPoZagrozeniu(glowa); break;
            case 8:
                if (argc > 1) zapiszDoPliku(argv[1], glowa);
                else printf("Brak nazwy pliku w argumencie!\n");
                break;
        }

    } while (wybor != 0);

    zwolnijPamiec(glowa);
    return 0;
}
