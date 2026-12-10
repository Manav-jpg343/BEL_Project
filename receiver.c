
#include <stdio.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main() {
    int server, client, n;
    char buffer[1024];
    struct sockaddr_in addr;

    server = socket(AF_INET, SOCK_STREAM, 0);

    int opt = 1;
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    if (bind(server, (struct sockaddr *)&addr, sizeof(addr)) < 0 ||
        listen(server, 1) < 0) {
        perror("Server error");
        close(server);
        return 1;
    }

    printf("Receiver waiting...\n");

    client = accept(server, NULL, NULL);
    if (client < 0) {
        perror("Accept failed");
        close(server);
        return 1;
    }

    printf("Sender connected!\n");

    while ((n = recv(client, buffer, sizeof(buffer), 0)) > 0) {
        fwrite(buffer, 1, n, stdout);
        fflush(stdout);
    }

    printf("\nData received successfully!\n");

    close(client);
    close(server);
    return 0;
}
