#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>
int main()
{
     int client_fd;
     char buffer[1024]={0};
     struct sockaddr_in server_addr;
     socklen_t len=sizeof(server_addr);

     client_fd=socket(AF_INET,SOCK_DGRAM,0);

     server_addr.sin_family=AF_INET;
     server_addr.sin_port=htons(8080);
     server_addr.sin_addr.s_addr=INADDR_ANY;
     
     char msgbuffer[1024]={'\0'};
     printf("Enter The String to be reversed\n");
     scanf("%s",msgbuffer);
     
     sendto(client_fd,msgbuffer,sizeof(msgbuffer),0,(struct sockaddr *)&server_addr,len);

     if(recvfrom(client_fd,buffer,sizeof(buffer),0, (struct sockaddr *)&server_addr,&len)<0)
     {
         perror("Error in Receiving\n");
         exit(EXIT_FAILURE);
     }
     
     printf("Reversed String is %s ",buffer);
     
     close(client_fd);
     
     return 0;
} 
