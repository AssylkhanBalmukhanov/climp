#!/bin/bash

# Define paths
SAMPLE="tests/sample.jpeg"
OUT="tests/out.png"
BIN="./bin/climp"

# Allow passing a wrapper (like valgrind) via environment variable
# If VALGRIND_CMD is empty, it runs normally.
CMD="$VALGRIND_CMD $BIN"

echo "------------------------------------------------"
if [ -n "$VALGRIND_CMD" ]; then
    echo "Running E2E Tests with VALGRIND..."
else
    echo "Running E2E Tests (Standard)..."
fi
echo "------------------------------------------------"

# 1. Check if binary exists
if [ ! -f "$BIN" ]; then
    echo "Error: Binary $BIN not found!"
    exit 1
fi

# 2. Check for sample image
if [ ! -f "$SAMPLE" ]; then
    echo "Warning: No 'sample.jpg' found in tests/. Skipping execution."
    # We exit 0 so Make doesn't fail if you just haven't added the image yet
    exit 0
fi

# 3. Test Resize
echo "[1/3] Testing Resize..."
$CMD "$SAMPLE" "$OUT" -resize 50 50
if [ $? -ne 0 ]; then
    echo "FAIL: Resize returned error code."
    exit 1
fi
rm -f "$OUT"

# 4. Test Crop
echo "[2/3] Testing Crop..."
$CMD "$SAMPLE" "$OUT" -crop 0 0 10 10
if [ $? -ne 0 ]; then echo "FAIL: Crop returned error."; exit 1; fi
rm -f "$OUT"

# 5. Test Rotate
echo "[3/3] Testing Rotate..."
$CMD "$SAMPLE" "$OUT" -rotate cw
if [ $? -ne 0 ]; then echo "FAIL: Rotate returned error."; exit 1; fi
rm -f "$OUT"

echo "SUCCESS: All E2E operations completed."
exit 0