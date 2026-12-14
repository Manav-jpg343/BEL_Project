
#include <stdio.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

struct Track {
    int track_id;
    int hour;
    int min;
    int sec;
    float millisec;
    float x;
    float y;
    float z;
};

int main() {
    int client;
    struct sockaddr_in addr;
    struct Track t;
    char buffer[1024];

    client = socket(AF_INET, SOCK_STREAM, 0);

    if (client < 0) {
        perror("Socket creation failed");
        return 1;
    }

    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    if (connect(client, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("Connection failed");
        close(client);
        return 1;
    }

    printf("Connected to receiver!\n");
    printf("Enter tracking data (-1 as Track ID to finish):\n");

    while (1) {

        printf("\nTrack ID: ");
        if (scanf("%d", &t.track_id) != 1)
            break;

        if (t.track_id == -1)
            break;

        printf("Hour: ");
        scanf("%d", &t.hour);

        printf("Minute: ");
        scanf("%d", &t.min);

        printf("Second: ");
        scanf("%d", &t.sec);

        printf("Milliseconds: ");
        scanf("%f", &t.millisec);

        printf("X: ");
        scanf("%f", &t.x);

        printf("Y: ");
        scanf("%f", &t.y);

        printf("Z: ");
        scanf("%f", &t.z);

        int len = snprintf(buffer, sizeof(buffer),
            "track_id: %d\n"
            "hour: %d\n"
            "min: %d\n"
            "sec: %d\n"
            "millisec: %.3f\n"
            "x: %.2f\n"
            "y: %.2f\n"
            "z: %.2f\n\n",
            t.track_id, t.hour, t.min, t.sec,
            t.millisec, t.x, t.y, t.z);

        int sent = 0;

        while (sent < len) {
            int n = send(client, buffer + sent, len - sent, 0);

            if (n <= 0) {
                perror("Sending failed");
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
