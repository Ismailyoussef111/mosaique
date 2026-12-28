#ifndef TAILLES_H
#define TAILLES_H

#include "image.h"

void ecrire_ppm(char *chemin, struct image I);
struct image changer_format(struct image I, int largeur, int hauteur);
void creer_tailles(struct image I, char *nom);

#endif
