#!/bin/bash
set -euo pipefail

PROJECT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

TEST_NETWORK="sis_ci_network_$$"
TEST_DB="sis_ci_db_$$"
APP_IMAGE="sis-app:1.0"
DB_IMAGE="postgres:latest"

cleanup() {
    echo "Cleaning up testing environment..."
    docker rm -fv "$TEST_DB" >/dev/null 2>&1 || true
    docker network rm "$TEST_NETWORK" >/dev/null 2>&1 || true
}

trap cleanup EXIT

if ! command -v docker >/dev/null 2>&1; then
    echo "ERROR: Docker is not installed."
    exit 1
fi

if ! docker info >/dev/null 2>&1; then
    echo "ERROR: Cannot access Docker daemon."
    exit 1
fi

echo "Building SIS application..."

docker build -t "$APP_IMAGE" "$PROJECT_DIR"

echo "Running unit tests..."

docker run --rm \
    --entrypoint ctest \
    "$APP_IMAGE" \
    --test-dir /app/build -R '^UnitTests$' -V

echo "Creating isolated testing environment..."

docker network create "$TEST_NETWORK"

docker run -d \
    --name "$TEST_DB" \
    --network "$TEST_NETWORK" \
    -e POSTGRES_USER=test_user \
    -e POSTGRES_PASSWORD=test_password \
    -e POSTGRES_DB=sis_test_db \
    --mount "type=bind,source=$PROJECT_DIR/database/init.sql,target=/docker-entrypoint-initdb.d/init.sql,readonly" \
    "$DB_IMAGE"

echo "Waiting for PostgreSQL..."

ATTEMPTS=0
MAX_ATTEMPTS=30

until docker exec "$TEST_DB" pg_isready \
    -h 127.0.0.1 \
    -U test_user \
    -d sis_test_db; do

    ATTEMPTS=$((ATTEMPTS + 1))

    if [ "$ATTEMPTS" -ge "$MAX_ATTEMPTS" ]; then
        echo "ERROR: Test database readiness timeout."
        exit 1
    fi

    sleep 2
done

echo "Running integration tests..."

docker run --rm \
    --network "$TEST_NETWORK" \
    -e "TEST_DB_CONNECTION=host=$TEST_DB port=5432 user=test_user password=test_password dbname=sis_test_db connect_timeout=5" \
    --entrypoint ctest \
    "$APP_IMAGE" \
    --test-dir /app/build -R '^IntegrationTests$' -V

echo "All automated tests passed successfully."
