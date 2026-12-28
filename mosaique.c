
#include <stdio.h>
#include <stdlib.h>
#include "image.h"
#define COLONNES 256
#define LIGNES 192
struct miniature {
    char nom[256];
    struct pixel moyenne;
};
int lire_ppm(const char *chemin, struct image *img);
// Compte les images disponibles.
// Renvoie le nombre d'images ou -1 si le fichier est inaccessible.
int compter_images(void) {
    FILE *f = fopen("IMAGES/pixels-images.liste", "r");
    if (f == NULL)
        return -1;
    char nom[256];
    int r, v, b;
    int n = 0;
    while (fscanf(f, "%255s %d %d %d", nom, &r, &v, &b) == 4) {
        n++;
    }
    fclose(f);
    return n;
}

// Charge les noms et les couleurs moyennes des n images.
// Renvoie un tableau alloue dynamiquement ou NULL en cas d'erreur.
// L'appelant doit liberer le tableau.
struct miniature *lire_liste(int n) {
    if (n <= 0)
        return NULL;
    FILE *f = fopen("IMAGES/pixels-images.liste", "r");
    if (f == NULL)
        return NULL;
    struct miniature *T;
    T = malloc(n * sizeof(struct miniature));
    if (T == NULL) {
        fclose(f);
        return NULL;
    }
    for (int i = 0; i < n; i++) {
        if (fscanf(f, "%255s %d %d %d", T[i].nom, &T[i].moyenne.r, &T[i].moyenne.v, &T[i].moyenne.b) != 4) {
            free(T);
            fclose(f);
            return NULL;
        }
    }
    fclose(f);
    return T;
}

// Calcule la couleur moyenne d'un morceau de 4x3 pixels.
// x et y sont les coordonnees du premier pixel du morceau.
// Le morceau doit etre entierement contenu dans I.
// Renvoie la couleur moyenne sans modifier I.
struct pixel moyenne_morceau(struct image I, int x, int y) {
    struct pixel M = {0, 0, 0};
    for (int j = 0; j < 3; j++) {
        for (int i = 0; i < 4; i++) {
            int k = (y+j)*I.largeur+x+i;
            M.r += I.pixels[k].r;
            M.v += I.pixels[k].v;
            M.b += I.pixels[k].b;
        }
    }
    M.r /= 12;
    M.v /= 12;
    M.b /= 12;
    return M;
}

// Renvoie le carre de la distance euclidienne entre A et B.
// Les composantes doivent etre comprises entre 0 et 255.
// Aucun effet de bord.
int distance_carre(struct pixel A, struct pixel B) {
    int dr = A.r-B.r;
    int dv = A.v-B.v;
    int db = A.b-B.b;
    return dr*dr+dv*dv+db*db;
}

// Recherche dans T l'image de couleur moyenne la plus proche de M.
// Renvoie son indice ou -1 si T est NULL ou n <= 0.
// En cas d'egalite, conserve le premier indice.
// Ne modifie pas T.
int chercher_image(struct miniature T[], int n, struct pixel M) {
    if (T == NULL || n <= 0)
        return -1;
    int imin = 0;
    for (int i = 1; i < n; i++) {
        if (distance_carre(M, T[i].moyenne) < distance_carre(M, T[imin].moyenne)) {
            imin = i;
        }
    }
    return imin;
}

// Associe une image a chaque morceau de 4x3 pixels.
// I doit etre une image valide de 1024x768.
// T doit contenir n miniatures avec n > 0.
// Modifie M en y stockant les indices des images choisies.
void creer_mosaique(struct image I, struct miniature T[], int n, int M[LIGNES][COLONNES]) {
    for (int y = 0; y < LIGNES; y++) {
        for (int x = 0; x < COLONNES; x++) {
            struct pixel C;
            C = moyenne_morceau(I, x*4, y*3);
            M[y][x] = chercher_image(T, n, C);
        }
    }
}

// Affiche dans le terminal les noms des images associees.
// Les indices de M doivent correspondre a des cases valides de T.
// Ne modifie ni T ni M.
void afficher_associations(struct miniature T[], int M[LIGNES][COLONNES]) {
    for (int y = 0; y < LIGNES; y++) {
        for (int x = 0; x < COLONNES; x++) {
            printf("%s ", T[M[y][x]].nom);
        }
        printf("\n");
    }
}

// Teste les distances nulles, differentes et maximales.
// Renvoie 1 si les tests reussissent, 0 sinon.
int tester_distance_carre(void) {
    struct pixel A = {10, 20, 30};
    struct pixel B = {20, 30, 40};
    struct pixel N = {0, 0, 0};
    struct pixel P = {255, 255, 255};
    if (distance_carre(A, A) == 0 &&
        distance_carre(A, B) == 300 &&
        distance_carre(B, A) == 300 &&
        distance_carre(N, P) == 195075) {
        printf("Test distance_carre : OK\n");
        return 1;
    }
    printf("Test distance_carre : ECHEC\n");
    return 0;
}

// Teste la recherche du minimum, les egalites et les cas limites.
// Renvoie 1 si les tests reussissent, 0 sinon.
int tester_chercher_image(void) {
    struct miniature T[3];
    struct pixel N = {0, 0, 0};
    struct pixel G = {100, 100, 100};
    struct pixel P = {255, 255, 255};
    T[0].moyenne = N;
    T[1].moyenne = G;
    T[2].moyenne = P;
    struct pixel A = {90, 90, 90};
    struct pixel B = {250, 250, 250};
    struct pixel C = {50, 50, 50};
    if (chercher_image(T, 3, A) == 1 &&
        chercher_image(T, 3, B) == 2 &&
        chercher_image(T, 3, C) == 0 &&
        chercher_image(T, 1, A) == 0 &&
        chercher_image(T, 0, A) == -1 &&
        chercher_image(NULL, 3, A) == -1) {
        printf("Test chercher_image : OK\n");
        return 1;
    }
    printf("Test chercher_image : ECHEC\n");
    return 0;
}

// Teste la moyenne d'un morceau de 12 pixels.
// Renvoie 1 si le resultat est correct, 0 sinon.
int tester_moyenne_morceau(void) {
    struct pixel P[12];
    struct image I;
    I.largeur = 4;
    I.hauteur = 3;
    I.range = 255;
    I.pixels = P;
    for (int i = 0; i < 12; i++) {
        P[i].r = i*10;
        P[i].v = 100;
        P[i].b = 200;
    }
    struct pixel M = moyenne_morceau(I, 0, 0);
    if (M.r == 55 && M.v == 100 && M.b == 200) {
        printf("Test moyenne_morceau : OK\n");
        return 1;
    }
    printf("Test moyenne_morceau : ECHEC\n");
    return 0;
}

// Initialise une image de test noire a gauche et blanche a droite.
// Renvoie 1 en cas de succes, 0 en cas d'echec d'allocation.
// Modifie la structure pointee par I.
int initialiser_image_test(struct image *I) {
    I->largeur = 1024;
    I->hauteur = 768;
    I->range = 255;
    I->pixels = malloc(1024*768*sizeof(struct pixel));
    if (I->pixels == NULL)
        return 0;
    for (int y = 0; y < 768; y++) {
        for (int x = 0; x < 1024; x++) {
            int k = y*1024+x;
            int c = 0;
            if (x >= 512)
                c = 255;
            I->pixels[k].r = c;
            I->pixels[k].v = c;
            I->pixels[k].b = c;
        }
    }
    return 1;
}

// Verifie les 49152 associations de l'image de test.
// Renvoie 1 si toutes les associations sont correctes, 0 sinon.
int tester_creer_mosaique(void) {
    struct image I;
    struct miniature T[2];
    struct pixel N = {0, 0, 0};
    struct pixel P = {255, 255, 255};
    int M[LIGNES][COLONNES];
    int correct = 1;
    if (initialiser_image_test(&I) == 0) {
        printf("Test mosaique : allocation impossible\n");
        return 0;
    }
    T[0].moyenne = N;
    T[1].moyenne = P;
    creer_mosaique(I, T, 2, M);
    for (int y = 0; y < LIGNES; y++) {
        for (int x = 0; x < COLONNES; x++) {
            if (x < 128 && M[y][x] != 0)
                correct = 0;
            if (x >= 128 && M[y][x] != 1)
                correct = 0;
        }
    }
    free(I.pixels);
    if (correct == 1)
        printf("Test creer_mosaique : OK\n");
    else
        printf("Test creer_mosaique : ECHEC\n");
    return correct;
}

// Lance les tests algorithmiques.
// Renvoie 1 si tous les tests reussissent, 0 sinon.
int tester_tout(void) {
    int a = tester_distance_carre();
    int b = tester_chercher_image();
    int c = tester_moyenne_morceau();
    int d = tester_creer_mosaique();
    return a && b && c && d;
}

// Programme principal.
int main(int argc, char *argv[]) {
    if (tester_tout() == 0)
        return 1;
    if (argc != 2) {
        printf("Utilisation : ./mosaique image.ppm\n");
        return 1;
    }
    struct image I = {0};
    if (lire_ppm(argv[1], &I) != 0)
        return 1;
    if (I.largeur != 1024 || I.hauteur != 768 || I.range != 255) {
        printf("Image de depart invalide\n");
        free(I.pixels);
        return 1;
    }
    int n = compter_images();
    if (n <= 0) {
        printf("Aucune miniature disponible\n");
        free(I.pixels);
        return 1;
    }
    struct miniature *T = lire_liste(n);
    if (T == NULL) {
        free(I.pixels);
        return 1;
    }
    int M[LIGNES][COLONNES];
    creer_mosaique(I, T, n, M);
    afficher_associations(T, M);
    free(T);
    free(I.pixels);
    return 0;
}
