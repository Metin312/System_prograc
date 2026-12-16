#!/bin/bash
set -euo pipefail

NETWORK_NAME="sis_network"
VOLUME_DATA="sis_data_v19"
DB_CONTAINER="sis_postgres"
APP_CONTAINER="sis_app"

handle_error() {
    echo "ERROR: Status check failed at line $1." >&2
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

echo "===== SIS System Status ====="

echo ""
echo "Application container:"

if docker container inspect "$APP_CONTAINER" >/dev/null 2>&1; then
    docker inspect --format '{{.State.Status}}' "$APP_CONTAINER"
else
    echo "Container does not exist."
fi

echo ""
echo "PostgreSQL container:"

if docker container inspect "$DB_CONTAINER" >/dev/null 2>&1; then
    docker inspect --format '{{.State.Status}}' "$DB_CONTAINER"
else
    echo "Container does not exist."
fi

echo ""
echo "Docker network:"

if docker network inspect "$NETWORK_NAME" >/dev/null 2>&1; then
    echo "$NETWORK_NAME exists."
else
    echo "$NETWORK_NAME does not exist."
fi

echo ""
echo "Database volume:"

if docker volume inspect "$VOLUME_DATA" >/dev/null 2>&1; then
    echo "$VOLUME_DATA exists."
else
    echo "$VOLUME_DATA does not exist."
fi

echo ""
echo "Status check completed."
