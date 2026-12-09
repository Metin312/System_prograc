FROM ubuntu:22.04

RUN apt-get update && apt-get install -y g++ cmake libpqxx-dev
WORKDIR /app

COPY CMakeLists.txt .
COPY src/ ./src/

RUN cmake -S . -B build && cmake --build build

CMD ["./build/sis"]
