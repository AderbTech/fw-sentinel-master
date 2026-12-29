#!/usr/bin/env bash
# Update the squashed subtree at external/fw-sentinel-common-interface.
# Usage:
#   scripts/update-common-interface.sh [commit-or-ref]
# Default ref: origin/cursor/sentinel-common-interface-cc25 (or pass a SHA).
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
PREFIX="external/fw-sentinel-common-interface"
REV_FILE="$ROOT/external/fw-sentinel-common-interface.rev"
REMOTE_NAME="common-interface"
REMOTE_URL="https://github.com/AderbTech/fw-sentinel-common-interface"
REF="${1:-cursor/sentinel-common-interface-cc25}"

cd "$ROOT"

if ! git remote get-url "$REMOTE_NAME" >/dev/null 2>&1; then
  git remote add "$REMOTE_NAME" "$REMOTE_URL"
fi

git fetch "$REMOTE_NAME" "$REF"
SHA="$(git rev-parse "$REMOTE_NAME/$REF" 2>/dev/null || git rev-parse "FETCH_HEAD")"

echo "Updating subtree to $SHA ($REF)…"
git subtree pull --prefix="$PREFIX" "$REMOTE_NAME" "$REF" --squash \
  -m "Update fw-sentinel-common-interface subtree to ${SHA:0:12}"

printf '%s\n' "$SHA" > "$REV_FILE"
echo "Recorded $SHA in $REV_FILE"
echo "Do not edit files under $PREFIX — update via this script only."
