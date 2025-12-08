#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>
int main()
{
     int server_fd,client_fd;
     char buffer[1024]={0};
     struct sockaddr_in server,client;
     socklen_t len1=sizeof(server);
     socklen_t len2=sizeof(client);

     server_fd=socket(AF_INET,SOCK_DGRAM,0);

     server.sin_family=AF_INET;
     server.sin_port=htons(8080);
     server.sin_addr.s_addr=INADDR_ANY;

     if(bind(server_fd,(struct sockaddr *)&server,len1)<0)
     {
        perror("Error in binding\n");
        exit(EXIT_FAILURE);
     }
     printf("Server is listening on port 8080\n");
     if(recvfrom(server_fd,buffer,sizeof(buffer),0,(struct sockaddr *)&client,&len2))
     {
        perror("Error in Receiving\n");
        exit(EXIT_FAILURE);
        return 1;
     }

     char msgbuffer[1024]={'\0'};
     strcpy(msgbuffer,buffer);

     int n=strlen(msgbuffer);

     for(int i=0;i<n;i++)
     {
        char ch=msgbuffer[i];
        msgbuffer[i]=msgbuffer[n-i-1];
        msgbuffer[n-i-1]=ch;
     }

     sendto(server_fd,msgbuffer,sizeof(msgbuffer),0,(struct sockaddr *)&client,len2);
     printf("Succes in Sending msg\n");
     close(server_fd);

     return 0;
}
