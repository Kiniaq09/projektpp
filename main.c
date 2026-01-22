#include <stdio.h>
#include <stdlib.h>
#include "artefakt.h"
#include "plikio.h"

int main(int argc, char *argv[]) {
    Artefakt *head = NULL;

    if (argc > 1) {
        head = wczytajZPliku(argv[1]);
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
        getchar();

        switch (wybor) {
            case 1: head = dodajArtefakt(head); break;
            case 2: head = usunArtefakt(head); break;
            case 3: edytujArtefakt(head); break;
            case 4: wyswietlArtefakty(head); break;
            case 5: szukajArtefaktow(head); break;
            case 6: head = sortujPoNazwie(head); break;
            case 7: head = sortujPoZagrozeniu(head); break;
            case 8:
                if (argc > 1) zapiszDoPliku(argv[1], head);
                else printf("Brak nazwy pliku w argumencie!\n");
                break;
        }

    } while (wybor != 0);

    zwolnijPamiec(head);
    return 0;
}