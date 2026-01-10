#ifndef IMAGE_H
#define IMAGE_H

#include <stdint.h>

typedef struct {
    int width;
    int height;
    int channels;
    unsigned char *data;
} Image;

/* IO Operations */
Image *image_load(const char *filename);
void image_save(const Image *img, const char *filename);
void image_free(Image *img);

/* Core Features (Geometry) */
// Resize using Nearest Neighbor interpolation
void image_resize(Image *img, int new_w, int new_h);

// Crop a rectangle (x, y, w, h)
void image_crop(Image *img, int x, int y, int crop_w, int crop_h);

// Rotate 90 degrees ('c' for clockwise, 'cc' for counter-clockwise)
void image_rotate(Image *img, const char *direction);

/* Bonus Features (Filters) */
void image_grayscale(Image *img);
void image_invert(Image *img);

#endif