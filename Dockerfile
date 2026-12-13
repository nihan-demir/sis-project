FROM ubuntu:24.04

RUN apt-get update && \
    apt-get install -y g++ libpq-dev && \
    rm -rf /var/lib/apt/lists/*

WORKDIR /app

COPY src/main.cpp .

RUN g++ -std=c++17 main.cpp \
    -I/usr/include/postgresql -lpq -o sis

ENV PGDATABASE=sis_db
ENV PGUSER=codespace

CMD ["./sis"]
