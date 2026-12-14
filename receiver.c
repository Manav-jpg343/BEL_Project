
#include <stdio.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <string.h>

int main() {
    int server, client;
    struct sockaddr_in addr;
    char buffer[1024];
    int n;

    // Create TCP socket
    server = socket(AF_INET, SOCK_STREAM, 0);

    if (server < 0) {
        perror("Socket creation failed");
        return 1;
    }

    // Allow address reuse
    int opt = 1;
    if (setsockopt(server, SOL_SOCKET, SO_REUSEADDR,
                   &opt, sizeof(opt)) < 0) {
        perror("setsockopt failed");
        close(server);
        return 1;
    }

    // Configure server address
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    // Bind socket
    if (bind(server, (struct sockaddr *)&addr,
             sizeof(addr)) < 0) {
        perror("Bind failed");
        close(server);
        return 1;
    }

    // Listen for sender
    if (listen(server, 5) < 0) {
        perror("Listen failed");
        close(server);
        return 1;
    }

    printf("Receiver waiting for sender...\n");
    fflush(stdout);

    // Accept sender connection
    client = accept(server, NULL, NULL);

    if (client < 0) {
        perror("Accept failed");
        close(server);
        return 1;
    }

    printf("Sender connected!\n\n");
    printf("========== RECEIVED TRACKING DATA ==========\n\n");
    fflush(stdout);

    // Receive and display data
    while ((n = recv(client, buffer, sizeof(buffer), 0)) > 0) {

        fwrite(buffer, 1, n, stdout);
        fflush(stdout);

    }

    if (n < 0) {
        perror("Receiving failed");
    } else {
        printf("\nData transmission completed!\n");
    }

    close(client);
    close(server);

    return 0;
}
