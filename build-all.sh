#!/bin/bash
#
# Build all DALi widget sample packages sequentially via gbs.
#
# Usage:
#   ./build-all.sh                 # default: armv7l
#   ./build-all.sh -A aarch64      # override arch / pass extra gbs args
#   ./build-all.sh --clean-once
#
set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

"$SCRIPT_DIR/build-dali.sh" "$@"
"$SCRIPT_DIR/build-dali-ui.sh" "$@"

echo ""
echo "All samples built successfully."
