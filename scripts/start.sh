#!/bin/bash
set -euo pipefail

NETWORK_NAME="sis_network"
VOLUME_DATA="sis_data_v19"
DB_CONTAINER="sis_postgres"
APP_CONTAINER="sis_app"
DB_IMAGE="postgres:latest"
APP_IMAGE="sis-app:1.0"

PROJECT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

NETWORK_CREATED=false
DB_CREATED=false
APP_CREATED=false

handle_error() {
    echo "ERROR: Startup failed at line $1." >&2
}

cleanup() {
    local EXIT_CODE=$?

    if [ "$EXIT_CODE" -ne 0 ]; then
        echo "Startup failed. Cleaning up..."

        if [ "$APP_CREATED" = true ]; then
            docker rm -f "$APP_CONTAINER" || true
        fi

        if [ "$DB_CREATED" = true ]; then
            docker rm -f "$DB_CONTAINER" || true
        fi

        if [ "$NETWORK_CREATED" = true ]; then
            docker network rm "$NETWORK_NAME" || true
        fi

        echo "Database volume preserved."
    fi
}

trap 'handle_error $LINENO' ERR
trap cleanup EXIT

if ! command -v docker >/dev/null 2>&1; then
    echo "ERROR: Docker is not installed." >&2
    exit 1
fi

if ! docker info >/dev/null 2>&1; then
    echo "ERROR: Cannot access Docker daemon." >&2
    exit 1
fi

if [ ! -f "$PROJECT_DIR/.env" ]; then
    echo "ERROR: .env file not found." >&2
    exit 1
fi
# shellcheck source=/dev/null
source "$PROJECT_DIR/.env"

: "${POSTGRES_USER:?POSTGRES_USER is required}"
: "${POSTGRES_PASSWORD:?POSTGRES_PASSWORD is required}"
: "${POSTGRES_DB:?POSTGRES_DB is required}"

if ! docker network inspect "$NETWORK_NAME" >/dev/null 2>&1; then
    docker network create "$NETWORK_NAME"
    NETWORK_CREATED=true
    echo "Network created successfully."
else
    echo "Network already exists."
fi

if ! docker volume inspect "$VOLUME_DATA" >/dev/null 2>&1; then
    docker volume create "$VOLUME_DATA"
    echo "Volume created successfully."
else
    echo "Volume already exists."
fi

if ! docker container inspect "$DB_CONTAINER" >/dev/null 2>&1; then

    docker create \
        --name "$DB_CONTAINER" \
        --network "$NETWORK_NAME" \
        -e POSTGRES_USER="$POSTGRES_USER" \
        -e POSTGRES_PASSWORD="$POSTGRES_PASSWORD" \
        -e POSTGRES_DB="$POSTGRES_DB" \
        -v "$VOLUME_DATA:/var/lib/postgresql" \
        --mount "type=bind,source=$PROJECT_DIR/database/init.sql,target=/docker-entrypoint-initdb.d/init.sql,readonly" \
        "$DB_IMAGE"

    DB_CREATED=true

fi

docker start "$DB_CONTAINER"

echo "Waiting for PostgreSQL..."

ATTEMPTS=0
MAX_ATTEMPTS=30

until docker exec "$DB_CONTAINER" pg_isready \
    -h 127.0.0.1 \
    -U "$POSTGRES_USER" \
    -d "$POSTGRES_DB"; do

    ATTEMPTS=$((ATTEMPTS + 1))

    if [ "$ATTEMPTS" -ge "$MAX_ATTEMPTS" ]; then
        echo "ERROR: PostgreSQL readiness timeout." >&2
        exit 1
    fi

    sleep 2

done

echo "PostgreSQL is ready."

echo "Building SIS application image..."

docker build -t "$APP_IMAGE" "$PROJECT_DIR"

echo "Application image built successfully."

if docker container inspect "$APP_CONTAINER" >/dev/null 2>&1; then
    docker rm -f "$APP_CONTAINER"
fi


docker create \
    --name "$APP_CONTAINER" \
    --network "$NETWORK_NAME" \
    -e DB_HOST="$DB_CONTAINER" \
    -e POSTGRES_USER="$POSTGRES_USER" \
    -e POSTGRES_PASSWORD="$POSTGRES_PASSWORD" \
    -e POSTGRES_DB="$POSTGRES_DB" \
    "$APP_IMAGE" "$@"






APP_CREATED=true

echo "Starting SIS application..."

docker start -a  "$APP_CONTAINER"

echo "SIS application finished successfully."
