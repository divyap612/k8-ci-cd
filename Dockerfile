FROM ubuntu:24.04

WORKDIR /app

COPY c-server /app/c-server

RUN chmod +x /app/c-server

EXPOSE 8080

CMD ["./c-server"]
