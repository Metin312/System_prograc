FROM ubuntu:22.04

RUN apt-get update && apt-get install -y g++ cmake libpqxx-dev pkg-config

WORKDIR /app

COPY CMakeLists.txt .
COPY include/ ./include/
COPY src/ ./src/
COPY tests/ ./tests/

RUN cmake -S . -B build && cmake --build build

ENTRYPOINT ["./build/sis"]

CMD ["--help"]
