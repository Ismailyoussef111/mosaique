#ifndef IMAGE_H
#define IMAGE_H

struct pixel {
    int r, v, b;
};

struct image {
    int hauteur, largeur;
    int range;
    struct pixel *pixels;
};

#endif
