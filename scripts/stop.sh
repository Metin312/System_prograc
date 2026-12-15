#!/bin/bash
set -euo pipefail

NETWORK_NAME="sis_network"
DB_CONTAINER="sis_postgres"
APP_CONTAINER="sis_app"

handle_error() {
    echo "ERROR: Shutdown failed at line $1." >&2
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

if docker container inspect "$APP_CONTAINER" >/dev/null 2>&1; then
    docker stop "$APP_CONTAINER"
    docker rm "$APP_CONTAINER"
    echo "Application container removed."
else
    echo "Application container does not exist."
fi

if docker container inspect "$DB_CONTAINER" >/dev/null 2>&1; then
    docker stop "$DB_CONTAINER"
    docker rm "$DB_CONTAINER"
    echo "PostgreSQL container removed."
else
    echo "PostgreSQL container does not exist."
fi

if docker network inspect "$NETWORK_NAME" >/dev/null 2>&1; then
    docker network rm "$NETWORK_NAME"
    echo "Network removed successfully."
else
    echo "Network does not exist."
fi

echo "SIS stopped successfully."
echo "Database volume preserved."
