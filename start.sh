#!/bin/bash
set -e

cd "$(dirname "$0")"

if [ ! -f .env ]; then
    cp .env.example .env
fi

source .env

docker network inspect "$DOCKER_NETWORK" >/dev/null 2>&1 || docker network create "$DOCKER_NETWORK"

docker volume inspect "$DOCKER_VOLUME" >/dev/null 2>&1 || docker volume create "$DOCKER_VOLUME"

if docker container inspect "$PGHOST" >/dev/null 2>&1; then
    docker start "$PGHOST"
else
    docker run -d \
        --name "$PGHOST" \
        --network "$DOCKER_NETWORK" \
        -e POSTGRES_USER="$POSTGRES_USER" \
        -e POSTGRES_PASSWORD="$POSTGRES_PASSWORD" \
        -e POSTGRES_DB="$POSTGRES_DB" \
        -v "$DOCKER_VOLUME:/var/lib/postgresql/data" \
        -v "$PWD/database/init.sql:/docker-entrypoint-initdb.d/init.sql:ro" \
        postgres:16
fi

echo "Waiting for PostgreSQL..."

for ((i=0; i<30; i++)); do
    if docker exec "$PGHOST" pg_isready -U "$POSTGRES_USER" -d "$POSTGRES_DB" >/dev/null 2>&1; then
        break
    fi
    sleep 1
done

docker exec "$PGHOST" pg_isready -U "$POSTGRES_USER" -d "$POSTGRES_DB"

docker build -t "$APP_IMAGE" .

mkdir -p "$(pwd)/logs"
docker run --rm -it \
    -v "$(pwd)/logs:/app/logs" \
    -e SIS_LOG_FILE=/app/logs/error.log \
    --network "$DOCKER_NETWORK" \
    -e PGHOST="$PGHOST" \
    -e PGUSER="$POSTGRES_USER" \
    -e PGPASSWORD="$POSTGRES_PASSWORD" \
    -e PGDATABASE="$POSTGRES_DB" \
    "$APP_IMAGE"
