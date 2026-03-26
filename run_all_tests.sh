echo "=========================================="
echo "  Flower Exchange - Batch Test Runner"
echo "=========================================="
echo ""

INPUT_DIR="backend/data/input"
OUTPUT_DIR="backend/data/output"
EXECUTABLE="backend/trader.exe"

if [ ! -f "$EXECUTABLE" ]; then
    echo "Error: Executable not found: $EXECUTABLE"
    echo "Please compile the project first using 'make' in the backend directory"
    exit 1
fi

mkdir -p "$OUTPUT_DIR"

if [ ! -d "$INPUT_DIR" ]; then
    echo "Error: Input directory not found: $INPUT_DIR"
    exit 1
fi

csv_count=$(find "$INPUT_DIR" -maxdepth 1 -name "*.csv" -type f | wc -l)

if [ $csv_count -eq 0 ]; then
    echo "No CSV files found in $INPUT_DIR"
    exit 0
fi

echo "Found $csv_count CSV file(s) to process"
echo ""

processed=0
failed=0

for input_file in "$INPUT_DIR"/*.csv; do
    [ -e "$input_file" ] || continue

    filename=$(basename "$input_file" .csv)

    output_file="$OUTPUT_DIR/${filename}_output.csv"

    echo "----------------------------------------"
    echo "Processing: $filename.csv"
    echo "Output to:  ${filename}_output.csv"
    echo "----------------------------------------"

    if "./$EXECUTABLE" "$input_file" "$output_file"; then
        echo "✓ Success"
        ((processed++))
    else
        echo "✗ Failed"
        ((failed++))
    fi

    echo ""
done

echo "=========================================="
echo "  Processing Complete"
echo "=========================================="
echo "Total files:     $csv_count"
echo "Successful:      $processed"
echo "Failed:          $failed"
echo ""
echo "Output files are in: $OUTPUT_DIR"
echo "=========================================="

exit 0
