#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int client_fd;
    struct sockaddr_in server_addr;
    char buffer[1024] = {0};
    socklen_t addr_len = sizeof(server_addr);

    // Create UDP socket
    client_fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (client_fd < 0)
    {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Server info
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Message to send
    char *msg = "Hello from UDP client";

    // Send message to server
    sendto(client_fd, msg, strlen(msg), 0,
           (struct sockaddr *)&server_addr, addr_len);

    printf("Message sent to server\n");

    // Receive server response
    int n = recvfrom(client_fd, buffer, sizeof(buffer), 0,
                     (struct sockaddr *)&server_addr, &addr_len);

    if (n < 0) 
    {
        perror("recvfrom failed");
        exit(EXIT_FAILURE);
    }

    buffer[n] = '\0';
    printf("Server says: %s\n", buffer);

    close(client_fd);
    return 0;
}
