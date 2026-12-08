FROM gcc:latest

WORKDIR /app

COPY server.c .

RUN gcc server.c -o c-server

EXPOSE 8080

CMD ["./c-server"]
