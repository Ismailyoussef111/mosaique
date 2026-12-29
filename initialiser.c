#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>    // strcasecmp
#include <dirent.h>     // opendir, readdir
#include <sys/stat.h>   // mkdir
#include "image.h"
#include "ppm.h"
#include "tailles.h"
#include "couleur.h"

#define BASE     "IMAGES/BASE"
#define BASE_PPM "IMAGES/BASE_PPM"
#define LISTE    "IMAGES/pixels-images.liste"

// Questions 1 et 2 : cree BASE_PPM puis 1024x768, 512x384, ..., 4x3.
// mkdir ne fait rien si le dossier existe deja.
void creer_dossiers(void) {
    char dossier[100];

    mkdir(BASE_PPM, 0755);
    for (int l = 1024; l >= 4; l = l / 2) {
        sprintf(dossier, "%s/%dx%d", BASE_PPM, l, l * 3 / 4);
        mkdir(dossier, 0755);
    }
}

// Renvoie 1 si le fichier a une extension d'image, 0 sinon.
// (ignore ".", ".." et les fichiers "ville.jpg:Zone.Identifier" de Windows)
int est_une_image(const char *fichier) {
    char *extensions[] = {".jpg", ".jpeg", ".png", ".bmp", ".webp", ".ppm"};
    const char *point = strrchr(fichier, '.');   // dernier point du nom

    if (point == NULL || point == fichier) return 0;
    for (int i = 0; i < 6; i++) {
        if (strcasecmp(point, extensions[i]) == 0) return 1;
    }
    return 0;
}

// Traite une image de BASE (questions a a g) et range sa couleur moyenne
// dans *moyenne. Renvoie 0 si OK, -1 en cas d'erreur.
int traiter_image(const char *fichier, const char *nom, struct pixel *moyenne) {
    char chemin[600], commande[1500];
    struct image I, J, K;

    // (a) conversion en ppm P3 avec magick
    sprintf(chemin, "%s/%s.ppm", BASE_PPM, nom);
    sprintf(commande, "magick \"%s/%s\" -auto-orient -strip -depth 8 -compress none \"%s\"",
            BASE, fichier, chemin);
    if (system(commande) != 0) {
        printf("Erreur magick sur %s\n", fichier);
        return -1;
    }

    // (b) lecture de l'image en memoire
    if (lire_ppm(chemin, &I) != 0) return -1;
    if (I.largeur < 4 || I.hauteur < 3) {
        printf("%s est trop petite\n", fichier);
        free(I.pixels);
        return -1;
    }

    // (c) format quatre tiers
    J = couper_quatre_tiers(I);
    printf("%s : %dx%d, coupee en %dx%d\n",
           nom, I.largeur, I.hauteur, J.largeur, J.hauteur);
    free(I.pixels);

    // (d) taille 1024x768
    K = redimensionner(J, 1024, 768);
    free(J.pixels);

    // (e), (f), (g) on enregistre, on divise par deux, jusqu'a 4x3
    while (1) {
        sprintf(chemin, "%s/%dx%d/%s.ppm", BASE_PPM, K.largeur, K.hauteur, nom);
        if (ecrire_ppm(chemin, K) != 0) {
            free(K.pixels);
            return -1;
        }
        if (K.largeur == 4) break;

        J = diviser_par_deux(K);
        free(K.pixels);
        K = J;
    }

    // K est maintenant l'image 4x3
    *moyenne = couleur_moyenne(K);
    free(K.pixels);
    return 0;
}

int main(void) {
    creer_dossiers();

    DIR *dossier = opendir(BASE);
    if (dossier == NULL) {
        printf("Dossier %s introuvable : lancez le programme depuis IN316_ISMAIL\n", BASE);
        return 1;
    }
    FILE *liste = fopen(LISTE, "w");
    if (liste == NULL) {
        printf("Erreur ecriture de %s\n", LISTE);
        closedir(dossier);
        return 1;
    }

    // Question 3 : on parcourt tous les fichiers de BASE
    struct dirent *entree;
    while ((entree = readdir(dossier)) != NULL) {
        char nom[256];
        struct pixel m;

        if (!est_une_image(entree->d_name)) continue;

        // nom du fichier sans l'extension
        strcpy(nom, entree->d_name);
        *strrchr(nom, '.') = '\0';

        // (h) une ligne "nom R G B" par image
        if (traiter_image(entree->d_name, nom, &m) == 0) {
            fprintf(liste, "%s %d %d %d\n", nom, m.r, m.v, m.b);
        }
    }

    fclose(liste);
    closedir(dossier);
    return 0;
}
