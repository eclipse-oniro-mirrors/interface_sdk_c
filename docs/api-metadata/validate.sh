#!/usr/bin/env bash
# Runs the C API metadata contract tests with the pinned dependency graph.
#
# The dependencies are installed into a temporary directory so the repository
# never needs a node_modules folder at its root: the OpenHarmony gate attributes
# every changed root-level file to a component, and a root lock file cannot be
# attributed. Keep this entry point and its lock file under docs/.
set -euo pipefail

HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
DEPS="$(mktemp -d /tmp/interface-sdk-c-api-metadata.XXXXXX)"
trap 'rm -rf "$DEPS"' EXIT

cp "${HERE}/package.json" "${HERE}/package-lock.json" "${DEPS}/"
(
  cd "${DEPS}"
  npm ci --no-audit --no-fund --silent
) >/dev/null

cd "${HERE}"
NODE_PATH="${DEPS}/node_modules" node --test tests/*.test.mjs
