#include "../src/libs/unity.h"
#include <stdlib.h>
#include "../src/image.h"

// Required by Unity
void setUp(void) {}
void tearDown(void) {}

// --- TESTS ---

void test_resize(void) {
    Image img;
    img.width = 2; img.height = 2; img.channels = 1;
    img.data = malloc(4);
    // 2x2 Image: [10, 20, 30, 40]
    img.data[0]=10; img.data[1]=20; img.data[2]=30; img.data[3]=40;

    image_resize(&img, 1, 1);

    TEST_ASSERT_EQUAL_INT(1, img.width);
    TEST_ASSERT_EQUAL_INT(1, img.height);
    TEST_ASSERT_EQUAL_UINT8(10, img.data[0]);

    free(img.data);
}

void test_crop(void) {
    Image img;
    img.width = 4; img.height = 4; img.channels = 1;
    img.data = calloc(16, 1);
    img.data[2 * 4 + 2] = 255; // Pixel at (2,2)

    image_crop(&img, 2, 2, 2, 2);

    TEST_ASSERT_EQUAL_INT(2, img.width);
    TEST_ASSERT_EQUAL_INT(2, img.height);
    TEST_ASSERT_EQUAL_UINT8(255, img.data[0]); // Top-left of new image

    free(img.data);
}

void test_rotate_cw(void) {
    Image img;
    img.width = 2; img.height = 1; img.channels = 1;
    img.data = malloc(2); img.data[0]=1; img.data[1]=2;

    image_rotate(&img, "cw");

    TEST_ASSERT_EQUAL_INT(1, img.width);
    TEST_ASSERT_EQUAL_INT(2, img.height);
    TEST_ASSERT_EQUAL_UINT8(1, img.data[0]);
    TEST_ASSERT_EQUAL_UINT8(2, img.data[1]);

    free(img.data);
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_resize);
    RUN_TEST(test_crop);
    RUN_TEST(test_rotate_cw);
    return UNITY_END();
}