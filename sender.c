
#include <stdio.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

struct Track {
    int track_id, hour, min, sec;
    float millisec, x, y, z;
};

int main() {
    int client;
    struct Track t;
    struct sockaddr_in addr;
    char buffer[1024];

    client = socket(AF_INET, SOCK_STREAM, 0);

    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    if (connect(client, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("Connection failed");
        close(client);
        return 1;
    }

    printf("Connected to receiver!\n");

    while (1) {
        printf("\nTrack ID (-1 to exit): ");
        if (scanf("%d", &t.track_id) != 1 || t.track_id == -1)
            break;

        printf("Hour Minute Second: ");
        if (scanf("%d %d %d", &t.hour, &t.min, &t.sec) != 3)
            break;

        printf("Milliseconds X Y Z: ");
        if (scanf("%f %f %f %f", &t.millisec, &t.x, &t.y, &t.z) != 4)
            break;

        int len = snprintf(buffer, sizeof(buffer),
            "track_id: %d\nhour: %d\nmin: %d\nsec: %d\n"
            "millisec: %.3f\nx: %.2f\ny: %.2f\nz: %.2f\n\n",
            t.track_id, t.hour, t.min, t.sec,
            t.millisec, t.x, t.y, t.z);

        int sent = 0;
        while (sent < len) {
            int n = send(client, buffer + sent, len - sent, 0);
            if (n <= 0) {
                perror("Send failed");
                close(client);
                return 1;
            }
            sent += n;
        }

        printf("Data sent successfully!\n");
    }

    shutdown(client, SHUT_WR);
    close(client);
    return 0;
}
