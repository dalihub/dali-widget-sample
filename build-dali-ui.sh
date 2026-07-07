#!/bin/bash
#
# Build Dali UI based widget sample packages sequentially via gbs.
#
# Usage:
#   ./build-dali-ui.sh                 # default: armv7l
#   ./build-dali-ui.sh -A aarch64      # override arch / pass extra gbs args
#   ./build-dali-ui.sh --clean-once
#
set -e

SAMPLES=(
    samples/dali-ui/widget/widget-app
    samples/dali-ui/widget/widget-viewer
)

GBS_ARGS=("$@")
if [[ ! " $* " =~ " -A " ]]; then
    GBS_ARGS=(-A armv7l "${GBS_ARGS[@]}")
fi

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$SCRIPT_DIR"

for sample in "${SAMPLES[@]}"; do
    echo ""
    echo "================================================================"
    echo " Building: $sample"
    echo "================================================================"
    gbs build --include-all --packaging-dir "$sample/packaging" "${GBS_ARGS[@]}"
done

echo ""
echo "All Dali UI widget samples built successfully."
