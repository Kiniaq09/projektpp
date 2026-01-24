#ifndef PLIKIO_H
#define PLIKIO_H

#include "artefakt.h"

Artefakt* wczytajZPliku(const char *nazwaPliku);
void zapiszDoPliku(const char *nazwaPliku, Artefakt *glowa);

#endif
