#!/usr/bin/env bash
# Compatibility entry point: validates build identity, notices and player data.
# Usage: package_release.sh <build dir> <platform tag> [package_release.py options]
# linux-* and macos-* tags produce a .tar.gz; other tags a .zip.
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD="${1:?build directory}"
TAG="${2:?platform tag}"
shift 2
exec "${PYTHON:-python3}" "$ROOT/scripts/package_release.py" "$BUILD" "$TAG" "$@"
