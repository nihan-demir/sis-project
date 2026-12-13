#!/bin/bash
set -e

cd "$(dirname "$0")"

if [ ! -f .env ]; then
    cp .env.example .env
fi

source .env

if docker container inspect "$PGHOST" >/dev/null 2>&1; then
    docker stop "$PGHOST"
    echo "PostgreSQL container stopped successfully."
else
    echo "PostgreSQL container does not exist."
fi
