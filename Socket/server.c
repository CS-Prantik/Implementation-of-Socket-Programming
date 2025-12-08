#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
int main()
{
    int server_fd,client_fd;
    struct sockaddr_in server_addr,client_addr;
    socklen_t len1=sizeof(server_addr);
    socklen_t len2=sizeof(client_addr);
    char buffer[1024]={0};

    server_fd=socket(AF_INET,SOCK_STREAM,0);
    //printf("%d\n",server_fd); it prints 3 means the successfull message
    server_addr.sin_family=AF_INET;
    server_addr.sin_port=htons(8080);
    server_addr.sin_addr.s_addr=INADDR_ANY;

    bind(server_fd,(struct sockaddr *)&server_addr,len1);
    listen(server_fd,5);
    printf("Server is listening\n");

    client_fd=accept(server_fd,(struct sockaddr *)&client_addr,&len2);
    //printf("%d",client_fd); it means it creates a newly socket for communication to client
    read(client_fd,buffer,sizeof(buffer));
    printf("Client Says %s\n",buffer);

    send(client_fd,"Hello from server",strlen("Hello from server"),0);
    close(client_fd);
    close(server_fd);
    return 0;
}
