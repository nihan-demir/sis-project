#!/bin/bash
set -euo pipefail

trap 'echo "ERROR: System shutdown failed." >&2' ERR

cd "$(dirname "$0")/.."

if [ ! -f .env ]; then
    cp .env.example .env
fi

# shellcheck disable=SC1091
source .env

app_containers=$(docker ps -aq --filter "label=sis.app=$PGHOST")

if [[ -n "$app_containers" ]]; then
    while IFS= read -r container_id; do
        docker rm -f "$container_id"
    done <<< "$app_containers"
fi

if docker container inspect "$PGHOST" >/dev/null 2>&1; then
    docker rm -f "$PGHOST"
fi

if docker network inspect "$DOCKER_NETWORK" >/dev/null 2>&1; then
    docker network rm "$DOCKER_NETWORK"
fi

echo "System stopped successfully."
echo "Database volume preserved."
