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

    server_fd=socket(AF_INET,SOCK_STREAM,0);

    server.sin_family=AF_INET;
    server.sin_port=htons(8080);
    server.sin_addr.s_addr=INADDR_ANY;

    if(bind(server_fd,(struct sockaddr *)&server,len1)<0)
    {
       perror("Error in binding\n");
       exit(EXIT_FAILURE);
    }

    listen(server_fd,5);
    printf("Server is running on port 8080");

    int num1,num2;
    char ch;

    client_fd=accept(server_fd,(struct sockaddr *)&client,&len2);
    if(client_fd<0)
    {
       perror("Error in Accepting\n");
       exit(EXIT_FAILURE);
    }
    read(client_fd,buffer,sizeof(buffer));
    sscanf(buffer,"%d %c %d",&num1,&ch,&num2);

    float result;
    switch(ch)
    {
       case '+':
       result=num1+num2;
       break;

       case '-':
       result=num1-num2;
       break;

      default:
      strcpy(buffer,"Invalid Operation");
      send(client_fd,buffer,sizeof(buffer),0);
      close(server_fd);
      close(client_fd);
      return 0;
    }
    char msgbuff[20];
    sprintf(msgbuff,"%.2f",result);
    send(client_fd,msgbuff,sizeof(msgbuff),0);

     close(server_fd);
     close(client_fd);

     return 0;
}
