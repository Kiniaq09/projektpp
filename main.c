#ifndef ARTIFACT_H
#define ARTIFACT_H

#define MAX_NAME 100
#define MAX_TEXT 100

typedef enum {
    BEZPIECZNY,
    NIESTABILNY,
    ZAKAZANY,
    KWARANTANNA,
    W_TRAKCIE_BADAN
} Status;

typedef struct {
    char nazwa[MAX_NAME];      
    char pochodzenie[MAX_TEXT];
    char cywilizacja[MAX_TEXT];
    int poziom_zagrozenia;    
    int rok_odkrycia;
    Status status;
} Artefakt;

#endif