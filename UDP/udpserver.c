#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>
int main()
{
    int server_socket;
    struct sockaddr_in server_addr,client_addr;
    socklen_t len1=sizeof(server_addr);
    socklen_t len2=sizeof(client_addr);
    char buffer[1024]={0};

    server_socket=socket(AF_INET,SOCK_DGRAM,0);
    if(server_socket<0)
    {
        printf("Socket Creation Failed\n");
        exit(EXIT_FAILURE);
    }
    server_addr.sin_family=AF_INET;
    server_addr.sin_port=htons(8080);
    server_addr.sin_addr.s_addr=INADDR_ANY;

    if(bind(server_socket,(struct sockaddr *)&server_addr,len1)<0)
    {
       perror("Binding Failed\n");
       close(server_socket);
       exit(EXIT_FAILURE);
    }

    int n=recvfrom(server_socket,buffer,sizeof(buffer),0,(struct sockaddr *)&client_addr,&len2);
    if(n<0)
    {
       perror("Failed in Receiving\n");
       exit(EXIT_FAILURE);
    }

    int x;
    printf("Enter The Size of the message\n");
    scanf("%d",&x);

    char str[x];
    for(int i=0;i<n;i++)
    scanf("%c",&str[i]);

    sendto(server_socket,str,sizeof(str),0,(struct sockaddr *)&client_addr,len1);
    close(server_socket);

    return 0;
}
