#include <stdio.h>
#include <stdlib.h>
#include "ppm.h"

// Lit un fichier PPM P3 et le stocke dans *img.
// Renvoie 0 si OK, -1 en cas d'erreur.
int lire_ppm(const char *chemin, struct image *img) {
    FILE *f = fopen(chemin, "r");
    if (f == NULL) {
        printf("Erreur ouverture de %s\n", chemin);
        return -1;
    }

    // en-tete : "P3", largeur, hauteur, valeur maximale
    if (fscanf(f, "P3 %d %d %d", &img->largeur, &img->hauteur, &img->range) != 3) {
        printf("%s n'est pas un fichier PPM P3\n", chemin);
        fclose(f);
        return -1;
    }

    int nb = img->largeur * img->hauteur;
    img->pixels = malloc(nb * sizeof(struct pixel));
    if (img->pixels == NULL) {
        printf("Erreur malloc\n");
        fclose(f);
        return -1;
    }

    for (int i = 0; i < nb; i++) {
        if (fscanf(f, "%d %d %d", &img->pixels[i].r,
                                  &img->pixels[i].v,
                                  &img->pixels[i].b) != 3) {
            printf("%s est incomplet\n", chemin);
            free(img->pixels);
            fclose(f);
            return -1;
        }
    }

    fclose(f);
    return 0;
}

// Ecrit l'image I dans un fichier PPM P3.
// Renvoie 0 si OK, -1 en cas d'erreur.
int ecrire_ppm(const char *chemin, struct image I) {
    FILE *f = fopen(chemin, "w");
    if (f == NULL) {
        printf("Erreur ecriture de %s\n", chemin);
        return -1;
    }
    fprintf(f, "P3\n%d %d\n%d\n", I.largeur, I.hauteur, I.range);
    for (int i = 0; i < I.largeur * I.hauteur; i++) {
        fprintf(f, "%d %d %d\n", I.pixels[i].r, I.pixels[i].v, I.pixels[i].b);
    }
    fclose(f);
    return 0;
}
