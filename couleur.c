#include "couleur.h"

// Renvoie la couleur moyenne de I (a appeler avec l'image 4x3).
struct pixel couleur_moyenne(struct image I) {
    struct pixel m = {0, 0, 0};
    int nb = I.largeur * I.hauteur;   // 12 pour l'image 4x3

    for (int i = 0; i < nb; i++) {
        m.r = m.r + I.pixels[i].r;
        m.v = m.v + I.pixels[i].v;
        m.b = m.b + I.pixels[i].b;
    }
    m.r = m.r / nb;
    m.v = m.v / nb;
    m.b = m.b / nb;
    return m;
}
