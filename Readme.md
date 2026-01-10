# CLIMP (Command Line Image Manipulation Program)

A versatile command-line tool written in C that enables users to perform geometric transformations and color manipulations on images. It utilizes the lightweight `stb_image` libraries for file handling and supports standard formats like JPEG and PNG.

## Features

### Resize Image
* **Description**: Resizes an input image to specific width and height dimensions using the Nearest Neighbor interpolation algorithm.
* **Acceptance criteria**:
    * The program accepts `-resize <width> <height>` flags.
    * The output image matches the exact dimensions provided.
    * The image content is scaled appropriately without memory errors.

### Crop Image
* **Description**: Extracts a rectangular region from the image based on coordinates and dimensions provided by the user.
* **Acceptance criteria**:
    * The program accepts `-crop <x> <y> <width> <height>` flags.
    * The output image consists only of the pixels within the specified rectangle.
    * If coordinates are out of bounds, the program handles it gracefully (does not crash).

### Rotate Image
* **Description**: Rotates the image 90 degrees in either a clockwise or counter-clockwise direction.
* **Acceptance criteria**:
    * The program accepts `-rotate <cw|ccw>` flags.
    * The output image width and height are swapped compared to the input.
    * The pixel orientation matches the specified direction.

### Optional Filters (Grayscale & Invert)
* **Description**: Converts images to grayscale or inverts color values.
* **Acceptance criteria**:
    * `-gray` produces a black-and-white image using luminance formulas.
    * `-invert` produces a negative of the image colors.

## Dependencies

* **GCC**: GNU Compiler Collection.
* **Make**: GNU Make build system.
* **CUnit**: Unit testing framework (Download handled automatically by Makefile).
* **curl**: Required to download dependencies.
* **stb_image / stb_image_write**: Single-header C libraries (Download handled automatically by Makefile).
* **Valgrind**: (Optional) Required only for running memory leak tests

## Build Instructions

1.  **Clone the repository:**
    ```bash
    git clone <repository_url>
    cd climp
    ```

2.  **Install Dependencies:**
    This command downloads the required `stb` headers and builds `CUnit` locally.
    ```bash
    make install_deps
    ```

3.  **Build the project:**
    ```bash
    make
    ```

4.  **Run tests:**
    Runs both unit tests (logic) and end-to-end smoke tests.
    ```bash
    make test
    ```

## Usage Examples
**Seeing usage:**
```bash
./bin/climp --help
```

**Resize an image to 800x600:**
```bash
./bin/climp input.jpg output.png -resize 800 600
```
**Crop a 100x100 square starting at (x=50, y=50):**
```bash

./bin/climp input.jpg output.png -crop 50 50 100 100
```
**Rotate an image 90 degrees clockwise:**

```bash

./bin/climp input.jpg output.png -rotate cw
```
**Convert an image to grayscale:**

```bash
./bin/climp input.jpg output.png -gray
```
