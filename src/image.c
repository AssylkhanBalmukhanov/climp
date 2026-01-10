#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "libs/stb_image.h"
#include "libs/stb_image_write.h"
#include "image.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>

Image *image_load(const char *filename) {
    Image *img = malloc(sizeof(Image));
    if (!img) return NULL;
    img->data = stbi_load(filename, &img->width, &img->height, &img->channels, 0);
    if (!img->data) {
        free(img);
        return NULL;
    }
    return img;
}

void image_save(const Image *img, const char *filename) {
    // Write as PNG
    stbi_write_png(filename, img->width, img->height, img->channels, img->data, img->width * img->channels);
}

void image_free(Image *img) {
    if (img) {
        if (img->data) stbi_image_free(img->data);
        free(img);
    }
}

// FEATURE 1: Resize (Nearest Neighbor)
void image_resize(Image *img, int new_w, int new_h) {
    if (new_w <= 0 || new_h <= 0) return;

    size_t new_size = new_w * new_h * img->channels;
    unsigned char *new_data = malloc(new_size);
    if (!new_data) return;

    double x_scale = (double)img->width / new_w;
    double y_scale = (double)img->height / new_h;

    for (int y = 0; y < new_h; y++) {
        for (int x = 0; x < new_w; x++) {
            // Find nearest pixel in original image
            int src_x = (int)(x * x_scale);
            int src_y = (int)(y * y_scale);

            int src_idx = (src_y * img->width + src_x) * img->channels;
            int dst_idx = (y * new_w + x) * img->channels;

            for (int c = 0; c < img->channels; c++) {
                new_data[dst_idx + c] = img->data[src_idx + c];
            }
        }
    }

    free(img->data);
    img->data = new_data;
    img->width = new_w;
    img->height = new_h;
}

// FEATURE 2: Crop
void image_crop(Image *img, int x, int y, int crop_w, int crop_h) {
    if (x < 0 || y < 0 || crop_w <= 0 || crop_h <= 0) return;
    if (x + crop_w > img->width || y + crop_h > img->height) return;

    size_t new_size = crop_w * crop_h * img->channels;
    unsigned char *new_data = malloc(new_size);
    if (!new_data) return;

    for (int row = 0; row < crop_h; row++) {
        // Source pointer at start of the row we want to copy
        unsigned char *src_row_ptr = img->data + ((y + row) * img->width * img->channels) + (x * img->channels);
        
        // Destination pointer
        unsigned char *dst_row_ptr = new_data + (row * crop_w * img->channels);
        
        // Copy the row slice
        memcpy(dst_row_ptr, src_row_ptr, crop_w * img->channels);
    }

    free(img->data);
    img->data = new_data;
    img->width = crop_w;
    img->height = crop_h;
}

// FEATURE 3: Rotate (CW and CCW)
void image_rotate(Image *img, const char *direction) {
    int new_w = img->height;
    int new_h = img->width;
    size_t new_size = new_w * new_h * img->channels;
    unsigned char *new_data = malloc(new_size);
    if (!new_data) return;

    int clockwise = (strcmp(direction, "cw") == 0);

    for (int y = 0; y < img->height; y++) {
        for (int x = 0; x < img->width; x++) {
            int src_idx = (y * img->width + x) * img->channels;
            int dest_x, dest_y;

            if (clockwise) {
                // (x, y) -> (h - 1 - y, x)
                dest_x = img->height - 1 - y;
                dest_y = x;
            } else {
                // (x, y) -> (y, w - 1 - x)
                dest_x = y;
                dest_y = img->width - 1 - x;
            }

            int dst_idx = (dest_y * new_w + dest_x) * img->channels;
            
            for (int c = 0; c < img->channels; c++) {
                new_data[dst_idx + c] = img->data[src_idx + c];
            }
        }
    }

    free(img->data);
    img->data = new_data;
    img->width = new_w;
    img->height = new_h;
}

// OPTIONAL: Grayscale
void image_grayscale(Image *img) {
    if (img->channels < 3) return;
    for (int i = 0; i < img->width * img->height * img->channels; i += img->channels) {
        unsigned char gray = (unsigned char)(0.299 * img->data[i] + 0.587 * img->data[i+1] + 0.114 * img->data[i+2]);
        memset(img->data + i, gray, 3);
    }
}

// OPTIONAL: Invert
void image_invert(Image *img) {
    for (int i = 0; i < img->width * img->height * img->channels; i++) {
        if (img->channels == 4 && (i + 1) % 4 == 0) continue; // Skip alpha
        img->data[i] = 255 - img->data[i];
    }
}