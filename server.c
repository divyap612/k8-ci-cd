#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main() {
    int server_fd, client_fd;
    struct sockaddr_in address;
    char request[2048];
    char body[4096];
    char response[8192];

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(8080);

    bind(server_fd, (struct sockaddr *)&address, sizeof(address));
    listen(server_fd, 10);

    printf("C application running on port 8080\n");

    while (1) {
        client_fd = accept(server_fd, NULL, NULL);

        memset(request, 0, sizeof(request));
        read(client_fd, request, sizeof(request) - 1);

        if (strstr(request, "GET /biggest?")) {
            int a = 0, b = 0;
            sscanf(strstr(request, "?") + 1, "a=%d&b=%d", &a, &b);

            snprintf(body, sizeof(body),
                "<h1>Biggest Number</h1><p>Numbers: %d and %d</p><h2>%d is largest</h2>",
                a, b, a > b ? a : b);
        }
        else if (strstr(request, "GET /factorial?")) {
            int n = 0;
            unsigned long long fact = 1;
            sscanf(strstr(request, "?") + 1, "n=%d", &n);

            if (n < 0 || n > 20) {
                snprintf(body, sizeof(body),
                    "<h1>Enter a number between 0 and 20</h1>");
            } else {
                for (int i = 1; i <= n; i++)
                    fact *= i;

                snprintf(body, sizeof(body),
                    "<h1>Factorial of %d = %llu</h1>", n, fact);
            }
        }
        else {
            snprintf(body, sizeof(body),
                "<h1>Welcome to C Application</h1>"
                "<p>/biggest?a=10&b=20</p>"
                "<p>/factorial?n=5</p>");
        }

        snprintf(response, sizeof(response),
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: text/html\r\n"
            "Content-Length: %zu\r\n"
            "Connection: close\r\n\r\n%s",
            strlen(body), body);

        write(client_fd, response, strlen(response));
        close(client_fd);
    }

    close(server_fd);
    return 0;
}
