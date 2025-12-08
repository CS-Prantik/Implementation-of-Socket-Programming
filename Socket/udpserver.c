#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() 
{
    int server_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t len = sizeof(client_addr);

    char buffer[1024] = {0};

    // Create UDP socket
    server_fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (server_fd < 0) 
    {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set server information
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind socket to port
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) 
    {
        perror("bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    printf("UDP Server is listening on port 8080\n");

    // Receive message
    int n = recvfrom(server_fd, buffer, sizeof(buffer), 0,
                     (struct sockaddr *)&client_addr, &len);
    if (n < 0) {
        perror("recvfrom failed");
        exit(EXIT_FAILURE);
    }

    buffer[n] = '\0';  // Null-terminate received string
    printf("Client says: %s\n", buffer);

    // Send response
    char *msg = "Hello from UDP server";
    sendto(server_fd, msg, strlen(msg), 0,
           (struct sockaddr *)&client_addr, len);

    close(server_fd);
    return 0;
}
