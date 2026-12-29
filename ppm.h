#ifndef PPM_H
#define PPM_H

#include "image.h"

int lire_ppm(const char *chemin, struct image *img);
int ecrire_ppm(const char *chemin, struct image I);

#endif
