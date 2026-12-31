#include <stdio.h>
#include <stdlib.h>
#include "tailles.h"

// Reserve la memoire pour une image de la taille demandee.
struct image nouvelle_image(int largeur, int hauteur, int range) {
    struct image J;
    J.largeur = largeur;
    J.hauteur = hauteur;
    J.range = range;
    J.pixels = malloc(largeur * hauteur * sizeof(struct pixel));
    if (J.pixels == NULL) {
        printf("Erreur malloc\n");
        exit(1);
    }
    return J;
}

// (c) Coupe les bords de I pour avoir une image 4/3.
struct image couper_quatre_tiers(struct image I) {
    int largeur = I.largeur;
    int hauteur = I.hauteur;

    if (largeur * 3 > hauteur * 4)
        largeur = hauteur * 4 / 3;      // trop large
    else
        hauteur = largeur * 3 / 4;      // trop haute

    int gauche = (I.largeur - largeur) / 2;   // colonnes enlevees a gauche
    int haut = (I.hauteur - hauteur) / 2;     // lignes enlevees en haut

    struct image J = nouvelle_image(largeur, hauteur, I.range);
    for (int i = 0; i < hauteur; i++) {
        for (int j = 0; j < largeur; j++) {
            J.pixels[i * largeur + j] = I.pixels[(i + haut) * I.largeur + j + gauche];
        }
    }
    return J;
}

// (d) Agrandit ou reduit I : chaque pixel de J copie un pixel de I.
struct image redimensionner(struct image I, int largeur, int hauteur) {
    struct image J = nouvelle_image(largeur, hauteur, I.range);

    for (int i = 0; i < hauteur; i++) {
        for (int j = 0; j < largeur; j++) {
            int x = i * I.hauteur / hauteur;    // ligne dans I
            int y = j * I.largeur / largeur;    // colonne dans I
            J.pixels[i * largeur + j] = I.pixels[x * I.largeur + y];
        }
    }
    return J;
}

// (f) (g) Divise la taille par deux : 1 pixel = moyenne d'un carre de 2x2.
struct image diviser_par_deux(struct image I) {
    struct image J = nouvelle_image(I.largeur / 2, I.hauteur / 2, I.range);

    for (int i = 0; i < J.hauteur; i++) {
        for (int j = 0; j < J.largeur; j++) {
            // les 4 pixels du carre
            struct pixel a = I.pixels[2*i * I.largeur + 2*j];
            struct pixel b = I.pixels[2*i * I.largeur + 2*j+1];
            struct pixel c = I.pixels[(2*i+1) * I.largeur + 2*j];
            struct pixel d = I.pixels[(2*i+1) * I.largeur + 2*j+1];

            struct pixel m;
            m.r = (a.r + b.r + c.r + d.r) / 4;
            m.v = (a.v + b.v + c.v + d.v) / 4;
            m.b = (a.b + b.b + c.b + d.b) / 4;
            J.pixels[i * J.largeur + j] = m;
        }
    }
    return J;
}
