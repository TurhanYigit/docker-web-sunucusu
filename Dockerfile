FROM ubuntu:22.04

RUN apt-get update && apt-get install -y g++ && rm -rf /var/lib/apt/lists/*

WORKDIR /app

COPY server.cpp .

RUN g++ -O2 server.cpp -o server

EXPOSE 8080

CMD ["./server"]