#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
int main()
{
    int server_fd,client_fd;
    char buffer[1024]={0};
    struct sockaddr_in server_addr,client_addr;
    socklen_t len1=sizeof(server_fd);
    socklen_t len2=sizeof(server_fd);

    server_fd=socket(AF_INET,SOCK_STREAM,0);
    server_addr.sin_family=AF_INET;
    server_addr.sin_port=htons(8080);
    server_addr.sin_addr.s_addr=INADDR_ANY;

    bind(server_fd,(struct sockaddr *)&server_addr,len1);
    listen(server_fd,5);
    printf("Server is listening\n");

    client_fd=accept(server_fd,(struct sockaddr *)&client_addr,&len2);

    read(client_fd,buffer,sizeof(buffer));
    printf("Client says %s\n",buffer);

    char str[100]="Hello from server";
    send(client_fd,str,sizeof(str),0);

    close(client_fd);
    close(server_fd);
    return 0;
}
