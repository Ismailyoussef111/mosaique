#ifndef TAILLES_H
#define TAILLES_H

#include "image.h"

struct image couper_quatre_tiers(struct image I);
struct image redimensionner(struct image I, int largeur, int hauteur);
struct image diviser_par_deux(struct image I);

#endif
