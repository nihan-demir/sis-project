#!/bin/bash
set -e

cd "$(dirname "$0")"

if [ ! -f .env ]; then
    cp .env.example .env
fi

source .env

echo "WARNING: All database data will be deleted."
read -r -p "Are you sure? (yes/no): " answer

if [ "$answer" != "yes" ]; then
    echo "Reset cancelled."
    exit 0
fi

if docker container inspect "$PGHOST" >/dev/null 2>&1; then
    docker rm -f "$PGHOST"
fi

if docker volume inspect "$DOCKER_VOLUME" >/dev/null 2>&1; then
    docker volume rm "$DOCKER_VOLUME"
fi

echo "Database reset completed successfully."
echo "Run ./start.sh to initialize the system again."
