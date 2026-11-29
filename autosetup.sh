#!/usr/bin/env bash
set -euo pipefail
mkdir -p m4
set -x
exec autoreconf --install --symlink $*
