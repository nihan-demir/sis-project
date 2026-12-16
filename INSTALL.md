# Installation Guide

## Student Information System (SIS)

Developer: Nihan Demir
Course: System Programming
University: Fenerbahce University

## 1. System Requirements

- Docker Engine or Docker Desktop
- Git
- Bash
- Internet connection for downloading Docker images
- Linux, macOS or Windows with WSL2

Docker Compose is not required.

## 2. Clone the Repository

    git clone https://github.com/nihan-demir/sis-project.git
    cd sis-project

## 3. Environment Configuration

Create the environment configuration file:

    cp .env.example .env

The configuration contains:

- POSTGRES_USER
- POSTGRES_PASSWORD
- POSTGRES_DB
- PGHOST
- DOCKER_NETWORK
- DOCKER_VOLUME
- APP_IMAGE

The default configuration is intended for local development.
Use a strong database password for other environments.

Do not commit the .env file to GitHub.

## 4. Script Permissions

    chmod +x sis scripts/*.sh tests/*.sh

## 5. Start the Application

    ./scripts/start.sh

The startup script automatically:

1. Creates the Docker network.
2. Creates the persistent database volume.
3. Starts the PostgreSQL container.
4. Initializes the database on first startup.
5. Checks PostgreSQL readiness using pg_isready.
6. Builds the C++ application image.
7. Starts the Student Information System.

## 6. Verify the Installation

    ./scripts/status.sh
    ./sis list

A new database should display:

    No student records found.

## 7. Docker Hub Image

Public repository:

https://hub.docker.com/r/nihandemir/sis-project-app

Available tags:

    nihandemir/sis-project-app:latest
    nihandemir/sis-project-app:v1.0

Download the published image:

    docker pull nihandemir/sis-project-app:v1.0

Initialize the database and network:

    ./scripts/start.sh list

Run the published image using the configured database:

    (
        source .env
        mkdir -p logs
        docker run --rm -it \
            --label "sis.app=$PGHOST" \
            --network "$DOCKER_NETWORK" \
            -v "$PWD/logs:/app/logs" \
            -e SIS_LOG_FILE=/app/logs/error.log \
            -e PGHOST="$PGHOST" \
            -e PGUSER="$POSTGRES_USER" \
            -e PGPASSWORD="$POSTGRES_PASSWORD" \
            -e PGDATABASE="$POSTGRES_DB" \
            nihandemir/sis-project-app:v1.0
    )

## 8. Native Compilation on Ubuntu

Install development dependencies:

    sudo apt-get update
    sudo apt-get install -y g++ cmake make pkg-config libpqxx-dev shellcheck

Build the application:

    cmake -S . -B build -DBUILD_TESTING=ON
    cmake --build build

Native execution requires an initialized PostgreSQL database
reachable from the host and appropriate PostgreSQL connection
environment variables.

## 9. Run Automated Tests

Unit tests:

    ctest --test-dir build --output-on-failure

Integration and rollback tests:

    ./tests/integration_tests.sh

Bash script validation:

    shellcheck sis scripts/*.sh tests/*.sh

## 10. Stop the System

    ./scripts/stop.sh

Application containers, the database container and the Docker
network are removed. The database volume is preserved.

## 11. Reset the System

    ./scripts/reset.sh

Enter yes only if all database records should be permanently deleted.

Restart the system:

    ./scripts/start.sh

## 12. Troubleshooting

### Docker daemon is unavailable

Start Docker Desktop or Docker Engine and run:

    docker info

### Database connection failure

Check the environment configuration and run:

    ./scripts/status.sh

### Permission denied

    chmod +x sis scripts/*.sh tests/*.sh

### Compilation failure

Verify that the required development packages are installed.

### Application errors

Inspect the application log:

    tail -n 20 logs/error.log

## 13. Additional Documentation

- README.md: Project overview
- MANUAL.md: Application usage guide
- GitHub Wiki: Development documentation
