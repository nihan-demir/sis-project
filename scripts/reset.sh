#!/bin/bash
set -euo pipefail

trap 'echo "ERROR: System reset failed." >&2' ERR

cd "$(dirname "$0")/.."

if [ ! -f .env ]; then
    cp .env.example .env
fi

# shellcheck disable=SC1091
source .env

echo "WARNING: All database data will be deleted."
read -r -p "Are you sure? (yes/no): " answer

if [[ "$answer" != "yes" ]]; then
    echo "Reset cancelled."
    exit 0
fi

bash scripts/stop.sh

if docker volume inspect "$DOCKER_VOLUME" >/dev/null 2>&1; then
    docker volume rm "$DOCKER_VOLUME"
fi

echo "System reset completed successfully."
echo "Run ./scripts/start.sh to initialize the system."
