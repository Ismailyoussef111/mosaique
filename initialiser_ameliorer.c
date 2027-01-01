#include <stdio.h>
#include <stdlib.h>
#include <string.h>     // strcpy, strrchr, strcmp
#include <dirent.h>     // opendir, readdir
#include <sys/stat.h>   // mkdir
#include "image.h"
#include "ppm.h"
#include "tailles.h"
#include "couleur.h"
#define N 140
#define BASE     "IMAGES/BASE"
#define BASE_PPM "IMAGES/BASE_PPM"
#define LISTE    "IMAGES/pixels-images.liste"


void creer_dossiers() {
    int large=1024;
    int haut=768;
    char dossier[100];
    mkdir(BASE_PPM,0755);
    while(haut>=3&&large>=4){
        sprintf(dossier,"%s/%dx%d",BASE_PPM,large,haut);
        mkdir(dossier,0755);
        haut=haut/2;
        large=large/2;
    }
}

int traiter_image(char *fichier, char *nom, struct pixel *moyenne) {
    char chemin[600], commande[1500];
    struct image I, J, K;


    sprintf(chemin, "%s/%s.ppm", BASE_PPM, nom);
    sprintf(commande, "magick \"%s/%s\" -auto-orient -strip -depth 8 -compress none \"%s\"",
            BASE, fichier, chemin);
    if (system(commande) != 0) {
        printf("Erreur magick sur %s\n", fichier);
        return -1;
    }


    if (lire_ppm(chemin, &I) != 0) return -1;
    if (I.largeur < 4 || I.hauteur < 3) {
        printf("%s est trop petite\n", fichier);
        free(I.pixels);
        return -1;
    }

    J = couper_quatre_tiers(I);
    printf("%s : %dx%d, coupee en %dx%d\n",
           nom, I.largeur, I.hauteur, J.largeur, J.hauteur);
    free(I.pixels);


    K = redimensionner(J, 1024, 768);
    free(J.pixels);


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

const char *V[N]={".jpg", ".jpeg", ".jpe", ".jif", ".jfif", ".jfi",
    ".png", ".apng", ".gif", ".bmp", ".dib",
    ".tif", ".tiff", ".webp", ".ico", ".cur",
    ".avif", ".avifs", ".heif", ".heifs", ".heic", ".heics",
    ".jxl", ".qoi", ".bpg", ".flif",
    ".jp2", ".j2k", ".j2c", ".jpc", ".jpf", ".jpx", ".jpm", ".mj2",
    ".jxr", ".wdp", ".hdp",
    ".svg", ".svgz", ".eps", ".ps", ".ai", ".pdf",
    ".cdr", ".wmf", ".emf", ".wmz", ".emz", ".cgm", ".odg",
    ".raw", ".dng",
    ".cr2", ".cr3", ".crw",
    ".nef", ".nrw",
    ".arw", ".srf", ".sr2",
    ".raf",
    ".orf",
    ".rw2",
    ".pef", ".ptx",
    ".srw",
    ".x3f",
    ".3fr", ".fff",
    ".iiq",
    ".dcr", ".kdc", ".k25",
    ".mrw",
    ".mef",
    ".mos",
    ".erf",
    ".rwl",
    ".gpr",
    ".psd", ".psb", ".xcf", ".kra", ".ora", ".clip",
    ".afphoto", ".afdesign", ".cpt", ".psp", ".pspimage",
    ".procreate", ".sketch", ".fig", ".ase", ".aseprite",
    ".hdr", ".exr", ".rgbe", ".pfm",
    ".dds", ".tga", ".ktx", ".ktx2", ".astc", ".pvr", ".vtf",
    ".pbm", ".pgm", ".ppm", ".pnm", ".pam",
    ".xbm", ".xpm", ".xwd", ".pcx", ".dcx",
    ".ras", ".sun", ".sgi", ".rgb", ".rgba", ".bw",
    ".pict", ".pct", ".pic", ".iff", ".lbm", ".wbmp",
    ".mng", ".jng", ".icns",
    ".dcm", ".dicom", ".fits", ".fit", ".fts",
    ".nii", ".nrrd", ".dpx", ".cin",};

int est_une_image(const char *extension) {
     int cpt=0;
    while(cpt<N){
        if (strcasecmp(V[cpt], extension)==0){
            return 1;
        }
        cpt = cpt+1;
    }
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

        // on saute les fichiers qui ne sont pas des images
        strcpy(nom, entree->d_name);
        char *point = strrchr(nom, '.');    // dernier point du nom
        if (point == NULL || est_une_image(point) == 0) continue;
        *point = '\0';                      // on enleve l'extension

        // (h) une ligne "nom R G B" par image
        if (traiter_image(entree->d_name, nom, &m) == 0) {
            fprintf(liste, "%s %d %d %d\n", nom, m.r, m.v, m.b);
        }
    }

    fclose(liste);
    closedir(dossier);
    return 0;
}
