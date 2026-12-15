#!/bin/bash
set -euo pipefail

APP_IMAGE="sis-app:1.0"
VERSION="v1.0"

PROJECT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

handle_error() {
    echo "ERROR: Image publishing failed at line $1." >&2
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

read -r -p "Enter your Docker Hub username: " DOCKER_USERNAME

if [ -z "$DOCKER_USERNAME" ]; then
    echo "ERROR: Username cannot be empty." >&2
    exit 1
fi

REMOTE_IMAGE="$DOCKER_USERNAME/sis-project-app"

echo "Building SIS application image..."

docker build -t "$APP_IMAGE" "$PROJECT_DIR"

echo "Logging into Docker Hub..."

docker login -u "$DOCKER_USERNAME"

echo "Tagging application image..."

docker tag "$APP_IMAGE" "$REMOTE_IMAGE:$VERSION"
docker tag "$APP_IMAGE" "$REMOTE_IMAGE:latest"

echo "Uploading application image..."

docker push "$REMOTE_IMAGE:$VERSION"
docker push "$REMOTE_IMAGE:latest"

echo "Images published successfully."

echo "$REMOTE_IMAGE:$VERSION"
echo "$REMOTE_IMAGE:latest"0
