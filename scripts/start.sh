#!/bin/bash
set -euo pipefail

network_created=false
container_created=false
startup_complete=false

cleanup() {
    local exit_code=$?
    trap - EXIT

    if [[ "$exit_code" -ne 0 && "$startup_complete" == false ]]; then
        echo "ERROR: System startup failed." >&2
        echo "Cleaning up newly created resources..."

        if [[ "$container_created" == true ]]; then
            docker rm -f "$PGHOST" >/dev/null 2>&1 || true
        fi

        if [[ "$network_created" == true ]]; then
            docker network rm "$DOCKER_NETWORK" >/dev/null 2>&1 || true
        fi

        echo "Database volume preserved."
    fi

    exit "$exit_code"
}

trap cleanup EXIT
trap 'exit 130' INT
trap 'exit 143' TERM

cd "$(dirname "$0")/.."

if [ ! -f .env ]; then
    cp .env.example .env
fi

# shellcheck disable=SC1091
source .env

if ! docker network inspect "$DOCKER_NETWORK" >/dev/null 2>&1; then
    docker network create "$DOCKER_NETWORK"
    network_created=true
fi

docker volume inspect "$DOCKER_VOLUME" >/dev/null 2>&1 ||
    docker volume create "$DOCKER_VOLUME"

if docker container inspect "$PGHOST" >/dev/null 2>&1; then
    docker start "$PGHOST"
else
    container_created=true
    docker run -d \
        --name "$PGHOST" \
        --network "$DOCKER_NETWORK" \
        -e POSTGRES_USER="$POSTGRES_USER" \
        -e POSTGRES_PASSWORD="$POSTGRES_PASSWORD" \
        -e POSTGRES_DB="$POSTGRES_DB" \
        -v "$DOCKER_VOLUME:/var/lib/postgresql" \
        -v "$PWD/database/init.sql:/docker-entrypoint-initdb.d/init.sql:ro" \
        postgres:latest
fi

echo "Waiting for PostgreSQL..."

for ((i=0; i<60; i++)); do
    if docker exec "$PGHOST" pg_isready \
        -h 127.0.0.1 \
        -U "$POSTGRES_USER" \
        -d "$POSTGRES_DB" >/dev/null 2>&1; then
        break
    fi
    sleep 1
done

docker exec "$PGHOST" pg_isready \
    -h 127.0.0.1 \
    -U "$POSTGRES_USER" \
    -d "$POSTGRES_DB"

docker build -t "$APP_IMAGE" .

mkdir -p logs

run_options=(--rm -i --label "sis.app=$PGHOST")

if [[ -t 0 && -t 1 ]]; then
    run_options+=(-t)
fi

startup_complete=true

docker run "${run_options[@]}" \
    --network "$DOCKER_NETWORK" \
    -v "$PWD/logs:/app/logs" \
    -e SIS_LOG_FILE=/app/logs/error.log \
    -e PGHOST="$PGHOST" \
    -e PGUSER="$POSTGRES_USER" \
    -e PGPASSWORD="$POSTGRES_PASSWORD" \
    -e PGDATABASE="$POSTGRES_DB" \
    "$APP_IMAGE" ./sis "$@"
