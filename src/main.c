#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "image.h"

void print_usage(const char *prog) {
    printf("Usage: %s <input> <output> [command] [args...]\n", prog);
    printf("Commands:\n");
    printf("  -resize <w> <h>\n");
    printf("  -crop <x> <y> <w> <h>\n");
    printf("  -rotate <cw|ccw>\n");
    printf("  -gray\n");
    printf("  -invert\n");

}

int main(int argc, char **argv) {
    if (argc < 4) {
        print_usage(argv[0]);
        return 1;
    }

    Image *img = image_load(argv[1]);
    if (!img) {
        fprintf(stderr, "Failed to load image: %s\n", argv[1]);
        return 1;
    }

    // Parse commands starting from argv[3]
    char *cmd = argv[3];

    if (strcmp(cmd, "-resize") == 0) {
        if (argc < 6) { fprintf(stderr, "Resize needs width and height\n"); goto error; }
        int w = atoi(argv[4]);
        int h = atoi(argv[5]);
        image_resize(img, w, h);

    } else if (strcmp(cmd, "-crop") == 0) {
        if (argc < 8) { fprintf(stderr, "Crop needs x, y, w, h\n"); goto error; }
        int x = atoi(argv[4]);
        int y = atoi(argv[5]);
        int w = atoi(argv[6]);
        int h = atoi(argv[7]);
        image_crop(img, x, y, w, h);

    } else if (strcmp(cmd, "-rotate") == 0) {
        if (argc < 5) { fprintf(stderr, "Rotate needs cw or ccw\n"); goto error; }
        image_rotate(img, argv[4]);

    } else if (strcmp(cmd, "-gray") == 0) {
        image_grayscale(img);

    } else if (strcmp(cmd, "-invert") == 0) {
        image_invert(img);

    } else {
        fprintf(stderr, "Unknown command: %s\n", cmd);
        goto error;
    }

    image_save(img, argv[2]);
    image_free(img);
    printf("Done.\n");
    return 0;

    error:
        image_free(img);
    return 1;
}