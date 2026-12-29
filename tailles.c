#include <stdio.h>
#include <stdlib.h>
#include "tailles.h"

// Cree une image vide (pixels non remplis) de la taille demandee.
static struct image nouvelle_image(int largeur, int hauteur, int range) {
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

// Question (c) : garde le plus grand rectangle 4/3 au centre de I.
struct image couper_quatre_tiers(struct image I) {
    int largeur = I.largeur;
    int hauteur = I.hauteur;

    if (I.largeur * 3 > I.hauteur * 4)
        largeur = I.hauteur * 4 / 3;    // trop large : on coupe a gauche et a droite
    else
        hauteur = I.largeur * 3 / 4;    // trop haute : on coupe en haut et en bas

    // taille de la bande du haut et de celle de gauche ;
    // la bande opposee a la meme taille, ou 1 pixel de plus
    int haut = (I.hauteur - hauteur) / 2;
    int gauche = (I.largeur - largeur) / 2;

    struct image J = nouvelle_image(largeur, hauteur, I.range);
    for (int i = 0; i < hauteur; i++) {
        for (int j = 0; j < largeur; j++) {
            J.pixels[i * largeur + j] = I.pixels[(i + haut) * I.largeur + (j + gauche)];
        }
    }
    return J;
}

// Moyenne des pixels de I, lignes i1 a i2-1 et colonnes j1 a j2-1.
static struct pixel moyenne_zone(struct image I, int i1, int i2, int j1, int j2) {
    long r = 0, v = 0, b = 0;
    int nb = (i2 - i1) * (j2 - j1);
    struct pixel m;

    for (int i = i1; i < i2; i++) {
        for (int j = j1; j < j2; j++) {
            struct pixel p = I.pixels[i * I.largeur + j];
            r += p.r;
            v += p.v;
            b += p.b;
        }
    }
    m.r = r / nb;
    m.v = v / nb;
    m.b = b / nb;
    return m;
}

// Question (d) : renvoie I mise a la taille largeur x hauteur.
// Chaque pixel de J est la moyenne de la zone de I qu'il recouvre.
struct image redimensionner(struct image I, int largeur, int hauteur) {
    struct image J = nouvelle_image(largeur, hauteur, I.range);

    for (int i = 0; i < hauteur; i++) {
        int i1 = i * I.hauteur / hauteur;
        int i2 = (i + 1) * I.hauteur / hauteur;
        if (i2 == i1) i2 = i1 + 1;      // I plus petite que J : au moins 1 pixel

        for (int j = 0; j < largeur; j++) {
            int j1 = j * I.largeur / largeur;
            int j2 = (j + 1) * I.largeur / largeur;
            if (j2 == j1) j2 = j1 + 1;

            J.pixels[i * largeur + j] = moyenne_zone(I, i1, i2, j1, j2);
        }
    }
    return J;
}

// Questions (f) et (g) : divise la taille de I par deux.
// 1 pixel = moyenne (division entiere) d'un carre de 2x2.
struct image diviser_par_deux(struct image I) {
    struct image J = nouvelle_image(I.largeur / 2, I.hauteur / 2, I.range);

    for (int i = 0; i < J.hauteur; i++) {
        for (int j = 0; j < J.largeur; j++) {
            struct pixel a = I.pixels[2*i * I.largeur + 2*j];
            struct pixel b = I.pixels[2*i * I.largeur + 2*j+1];
            struct pixel c = I.pixels[(2*i+1) * I.largeur + 2*j];
            struct pixel d = I.pixels[(2*i+1) * I.largeur + 2*j+1];

            J.pixels[i * J.largeur + j].r = (a.r + b.r + c.r + d.r) / 4;
            J.pixels[i * J.largeur + j].v = (a.v + b.v + c.v + d.v) / 4;
            J.pixels[i * J.largeur + j].b = (a.b + b.b + c.b + d.b) / 4;
        }
    }
    return J;
}
