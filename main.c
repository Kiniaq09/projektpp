#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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
        printf("2. Usun jeden artefakt\n");
        printf("3. Usun wiele (po statusie)\n"); 
        printf("4. Edytuj artefakt\n");
        printf("5. Wyswietl wszystkie artefakty\n");
        printf("6. Wyszukaj artefakty\n");
        printf("7. Sortuj po nazwie\n");
        printf("8. Sortuj po poziomie zagrozenia\n");
        printf("9. Zapisz do pliku\n");
        printf("0. Wyjscie\n");
        printf("Wybor: ");
        
        if (scanf("%d", &wybor) != 1) {
            while (getchar() != '\n');
            continue;
        }
        while (getchar() != '\n');

        switch (wybor) {
            case 1: glowa = dodajArtefakt(glowa); break;
            case 2: glowa = usunArtefakt(glowa); break;
            case 3: {
                char status[50];
                printf("Podaj status do usuniecia: ");
                fgets(status, 50, stdin);
                status[strcspn(status, "\n")] = 0;
                glowa = usunWieleArtefaktow(glowa, status); 
                break;
            }
            case 4: edytujArtefakt(glowa); break;
            case 5: wyswietlArtefakty(glowa); break;
            case 6: szukajArtefaktow(glowa); break;
            case 7: glowa = sortujPoNazwie(glowa); break;
            case 8: glowa = sortujPoZagrozeniu(glowa); break;
            case 9:
                if (argc > 1) zapiszDoPliku(argv[1], glowa);
                else printf("Brak nazwy pliku w argumencie!\n");
                break;
        }
    } while (wybor != 0);

    zwolnijPamiec(glowa);
    return 0;
}