#!/bin/sh

set -eu

SCRIPT_DIR=$(CDPATH= cd -- "$(dirname "$0")" && pwd)
PROJECT_DIR=$(CDPATH= cd -- "$SCRIPT_DIR/.." && pwd)

PENVBIN="${HOME}/.platformio/penv/bin/pio"

if [ ! -x "$PENVBIN" ]; then
  echo "PlatformIO was not found at $PENVBIN" >&2
  exit 1
fi

export PLATFORMIO_CORE_DIR="${PROJECT_DIR}/.platformio-core"

exec "$PENVBIN" "$@"
