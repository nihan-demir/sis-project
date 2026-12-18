#!/bin/bash
set -euo pipefail

cd "$(dirname "$0")/.."

TEST_NETWORK="sis-test-network-$$"
TEST_CONTAINER="sis-test-db-$$"
TEST_VOLUME="sis-test-volume-$$"
TEST_IMAGE="sis-app:integration-test"

cleanup() {
    docker rm -f "$TEST_CONTAINER" >/dev/null 2>&1 || true
    docker network rm "$TEST_NETWORK" >/dev/null 2>&1 || true
    docker volume rm "$TEST_VOLUME" >/dev/null 2>&1 || true
}

trap cleanup EXIT
trap 'exit 130' INT
trap 'exit 143' TERM

docker network create "$TEST_NETWORK"
docker volume create "$TEST_VOLUME"

docker run -d \
    --name "$TEST_CONTAINER" \
    --network "$TEST_NETWORK" \
    -e POSTGRES_USER=sis_test \
    -e POSTGRES_PASSWORD=test_password \
    -e POSTGRES_DB=sis_test_db \
    -v "$TEST_VOLUME:/var/lib/postgresql" \
    -v "$PWD/database/init.sql:/docker-entrypoint-initdb.d/init.sql:ro" \
    postgres:latest

echo "Waiting for test database..."

for ((i=0; i<60; i++)); do
    if docker exec "$TEST_CONTAINER" pg_isready \
        -h 127.0.0.1 \
        -U sis_test -d sis_test_db >/dev/null 2>&1; then
        break
    fi
    sleep 1
done

docker exec "$TEST_CONTAINER" pg_isready \
    -h 127.0.0.1 -U sis_test -d sis_test_db

docker build -t "$TEST_IMAGE" .

echo "Integration test environment ready."

run_sis() {
    docker run --rm \
        --network "$TEST_NETWORK" \
        -e PGHOST="$TEST_CONTAINER" \
        -e PGUSER=sis_test \
        -e PGPASSWORD=test_password \
        -e PGDATABASE=sis_test_db \
        "$TEST_IMAGE" ./sis "$@"
}

expect_failure() {
    if run_sis "$@"; then
        echo "[FAIL] Expected operation to fail."
        exit 1
    fi
}

run_sis list | grep -F "No student records found."
echo "[PASS] 1. Empty database"

run_sis add --id 1001 --name Ali \
    --surname Yilmaz --dept CSE \
    --email ali@school.edu
echo "[PASS] 2. Add student"

run_sis list | grep -F "ali@school.edu"
echo "[PASS] 3. List student"

expect_failure add --id 1001 --name Mehmet \
    --surname Kaya --dept CSE \
    --email mehmet@school.edu
echo "[PASS] 4. Duplicate ID rejected"

expect_failure add --id 1002 --name Ayse \
    --surname Kaya --dept CSE \
    --email invalid-email
echo "[PASS] 5. Invalid email rejected"

expect_failure add --id -5 --name Ali \
    --surname Yilmaz --dept CSE \
    --email ali@school.edu
echo "[PASS] 6. Negative ID rejected"

run_sis update --id 1001 \
    --email ali.updated@school.edu

run_sis list | grep -F "ali.updated@school.edu"
echo "[PASS] 7. Update student"

expect_failure update --id 9999 \
    --email missing@school.edu
echo "[PASS] 8. Missing student update rejected"

run_sis delete --id 1001
echo "[PASS] 9. Delete student"

run_sis list | grep -F "No student records found."
echo "[PASS] 10. Final database verification"

echo "All 10 integration tests passed."

echo "Running transaction rollback test..."

docker run --rm \
    --network "$TEST_NETWORK" \
    -e PGHOST="$TEST_CONTAINER" \
    -e PGUSER=sis_test \
    -e PGPASSWORD=test_password \
    -e PGDATABASE=sis_test_db \
    -v "$PWD/tests/rollback_test.cpp:/tmp/rollback_test.cpp:ro" \
    "$TEST_IMAGE" \
    bash -c 'g++ -std=c++17 -Wall -Wextra -Wpedantic /tmp/rollback_test.cpp $(pkg-config --cflags --libs libpqxx) -o /tmp/rollback_test && /tmp/rollback_test'

echo "All integration and rollback tests passed."
