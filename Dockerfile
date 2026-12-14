FROM ubuntu:24.04

RUN apt-get update && \
    apt-get install -y --no-install-recommends \
    g++ cmake make pkg-config libpqxx-dev && \
    rm -rf /var/lib/apt/lists/*

WORKDIR /app

COPY CMakeLists.txt .
COPY src/ src/
COPY include/ include/

RUN cmake -S . -B build -DBUILD_TESTING=OFF && \
    cmake --build build && \
    cp build/sis /app/sis

ENV PGDATABASE=sis_db
ENV PGUSER=codespace

CMD ["./sis"]
