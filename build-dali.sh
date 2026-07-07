#!/bin/bash
#
# Build Toolkit-based DALi widget sample packages sequentially via gbs.
#
# Usage:
#   ./build-dali.sh                 # default: armv7l
#   ./build-dali.sh -A aarch64      # override arch / pass extra gbs args
#   ./build-dali.sh --clean-once
#
set -e

SAMPLES=(
    samples/dali/widget-simple/widget-app-simple
    samples/dali/widget-simple/widget-viewer-simple
    samples/dali/widget/widget-app
    samples/dali/widget/widget-viewer
    samples/dali/widget-component/widget-app-component
    samples/dali/widget-component/widget-viewer-component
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
echo "All Toolkit-based DALi widget samples built successfully."
