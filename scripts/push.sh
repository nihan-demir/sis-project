#!/bin/bash
set -euo pipefail

trap 'echo "ERROR: Docker Hub push failed." >&2' ERR

cd "$(dirname "$0")/.."

if [ ! -f .env ]; then
    cp .env.example .env
fi

# shellcheck disable=SC1091
source .env

read -r -p "Docker Hub username: " DOCKERHUB_USERNAME

if [[ -z "$DOCKERHUB_USERNAME" ]]; then
    echo "Username cannot be empty."
    exit 1
fi

REMOTE_IMAGE="$DOCKERHUB_USERNAME/sis-project-app"

docker build -t "$APP_IMAGE" .

docker tag "$APP_IMAGE" "$REMOTE_IMAGE:latest"
docker tag "$APP_IMAGE" "$REMOTE_IMAGE:v1.0"

docker login -u "$DOCKERHUB_USERNAME"

docker push "$REMOTE_IMAGE:latest"
docker push "$REMOTE_IMAGE:v1.0"

echo "Images pushed successfully."
