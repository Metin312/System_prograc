#!/bin/bash
set -euo pipefail

VOLUME_DATA="sis_data_v19"

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

handle_error() {
    echo "ERROR: Reset failed at line $1." >&2
    exit 1
}

trap 'handle_error $LINENO' ERR

if ! command -v docker >/dev/null 2>&1; then
    echo "ERROR: Docker is not installed." >&2
    exit 1
fi

if ! docker info >/dev/null 2>&1; then
    echo "ERROR: Cannot access Docker daemon." >&2
    exit 1
fi

echo "WARNING: All student records will be permanently deleted."

read -r -p "Are you sure? (yes/no): " CONFIRM

if [ "$CONFIRM" != "yes" ]; then
    echo "Reset cancelled."
    exit 0
fi

bash "$SCRIPT_DIR/stop.sh"

if docker volume inspect "$VOLUME_DATA" >/dev/null 2>&1; then
    docker volume rm "$VOLUME_DATA"
    echo "Database volume removed."
else
    echo "Database volume does not exist."
fi

echo "SIS reset completed successfully."
