#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
int main()
{
     int client_socket;
     struct sockaddr_in server_addr;
     socklen_t len=sizeof(server_addr);
     char buffer[1024]={0};
     client_socket=socket(AF_INET,SOCK_STREAM,0);

     server_addr.sin_family=AF_INET;
     server_addr.sin_port=htons(8080);
     server_addr.sin_addr.s_addr=INADDR_ANY;

     int n=connect(client_socket,(struct sockaddr *)&server_addr,len);
     printf("%d",n);
     send(client_socket,"Hello from Client",strlen("Hello from client"),0);
     read(client_socket,buffer,sizeof(buffer));

     printf("Server says %s\n",buffer);
     close(client_socket);

     return 0;
}
