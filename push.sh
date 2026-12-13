#!/bin/bash
set -e

cd "$(dirname "$0")"

if [ ! -f .env ]; then
    cp .env.example .env
fi

source .env

read -r -p "Docker Hub username: " DOCKERHUB_USERNAME

if [ -z "$DOCKERHUB_USERNAME" ]; then
    echo "Username cannot be empty."
    exit 1
fi

REMOTE_IMAGE="$DOCKERHUB_USERNAME/sis-app:latest"

docker build -t "$APP_IMAGE" .
docker tag "$APP_IMAGE" "$REMOTE_IMAGE"
docker login -u "$DOCKERHUB_USERNAME"
docker push "$REMOTE_IMAGE"

echo "Image pushed successfully: $REMOTE_IMAGE"
