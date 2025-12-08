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

    client_fd=socket(AF_INET,SOCK_STREAM,0);

    server_addr.sin_family=AF_INET;
    server_addr.sin_port=htons(8080);
    server_addr.sin_addr.s_addr=INADDR_ANY;

    if(connect(client_fd,(struct sockaddr *)&server_addr,len)<0)
    {
       perror("Error in Connect\n");
       exit(EXIT_FAILURE);
    }

    int num1,num2;
    char ch;

   printf("Enter Two Integers\n");
   scanf("%d %d",&num1,&num2);

   printf("Enter Characters\n");
   scanf(" %c",&ch);

   char msgbuff[20];
   sprintf(msgbuff,"%d %c %d",num1,ch,num2);

   send(client_fd,msgbuff,sizeof(msgbuff),0);

   read(client_fd,buffer,sizeof(buffer));

   printf("The result is %s ",buffer);

   close(client_fd);
   return 0;
}
