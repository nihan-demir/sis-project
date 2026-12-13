#!/bin/bash
set -e

cd "$(dirname "$0")"

if [ ! -f .env ]; then
    cp .env.example .env
fi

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
