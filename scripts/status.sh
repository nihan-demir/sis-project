#!/bin/bash
set -euo pipefail

trap 'echo "ERROR: Status check failed." >&2' ERR

cd "$(dirname "$0")/.."

if [ ! -f .env ]; then
    cp .env.example .env
fi

# shellcheck disable=SC1091
source .env

echo "=== SIS System Status ==="

echo "--- PostgreSQL Container ---"
docker ps -a --filter "name=^/${PGHOST}$"

echo "--- Docker Network ---"
docker network ls --filter "name=$DOCKER_NETWORK"

echo "--- Docker Volume ---"
docker volume ls --filter "name=$DOCKER_VOLUME"

echo "--- Application Image ---"
docker image ls "$APP_IMAGE"

echo "=== Status Check Completed ==="
