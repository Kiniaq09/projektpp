#ifndef ARTEFAKT_H
#define ARTEFAKT_H

#define DL_NAZWA 100
#define DL_POCHODZENIE 100
#define DL_CYWILIZACJA 100
#define DL_STATUS 50

typedef struct Artefakt {
    char nazwa[DL_NAZWA];
    char pochodzenie[DL_POCHODZENIE];
    char cywilizacja[DL_CYWILIZACJA];
    int poziomZagrozenia;
    int rokOdkrycia;
    char status[DL_STATUS];
    struct Artefakt *nastepny;
} Artefakt;


Artefakt* dodajArtefakt(Artefakt *glowa);
Artefakt* usunArtefakt(Artefakt *glowa);
void edytujArtefakt(Artefakt *glowa);
void wyswietlArtefakty(Artefakt *glowa);
void szukajArtefaktow(Artefakt *glowa);
Artefakt* sortujPoNazwie(Artefakt *glowa);
Artefakt* sortujPoZagrozeniu(Artefakt *glowa);
void zwolnijPamiec(Artefakt *glowa);


Artefakt* usunWieleArtefaktow(Artefakt *glowa, char *statusDoUsuniecia);

#endif