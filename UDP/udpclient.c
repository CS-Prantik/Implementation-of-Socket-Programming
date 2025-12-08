#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
int main()
{
    int client_fd;
    struct sockaddr_in server_addr;
    socklen_t len=sizeof(server_addr);
    char buffer[1024]={0};

    server_addr.sin_family=AF_INET;
    server_addr.sin_port=htons(8080);
    server_addr.sin_addr.s_addr=INADDR_ANY;

    client_fd=socket(AF_INET,SOCK_DGRAM,0);
    if(client_fd<0)
    {
       perror("Socket Creation Failed\n");
       exit(EXIT_FAILURE);
    }

    int n;
    printf("Enter the Size of the message\n");
    scanf("%d",&n);

    char str[n];
    for(int i=0;i<n;i++)
    scanf("%c",&str[i]);

    sendto(client_fd,str,sizeof(str),0,(struct sockaddr *)&server_addr,len);
    printf("Message Send To Server\n");

    int m=recvfrom(client_fd,buffer,sizeof(buffer),0,(struct sockaddr *)&server_addr,&len);

    if(m<0)
    {
       perror("Received Failed\n");
       exit(EXIT_FAILURE);
   }

   printf("%s",buffer);

   close(client_fd);

   return 0;
}
