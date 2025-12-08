#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
int main()
{
    int client_fd;
    char buffer[1024]={0};
    struct sockaddr_in server_addr;
    socklen_t len1=sizeof(server_addr);

    client_fd=socket(AF_INET,SOCK_DGRAM,0);

    server_addr.sin_family=AF_INET;
    server_addr.sin_port=htons(8080);
    server_addr.sin_addr.s_addr=INADDR_ANY;

    int num1,num2;
    char ch;

    printf("Enter Two Numbers\n");
    scanf("%d %d",&num1,&num2);

    printf("Enter Operand\n");
    scanf(" %c",&ch);

    char msgbuffer[1024]={0};

    sprintf(msgbuffer,"%d %c %d",num1,ch,num2);

    sendto(client_fd,msgbuffer,sizeof(msgbuffer),0,(struct sockaddr *)&server_addr,len1);

    if(recvfrom(client_fd,buffer,sizeof(buffer),0,(struct sockaddr *)&server_addr,&len1)<0)
    {
        perror("Error in Receiving Data\n");
        exit(EXIT_FAILURE);
    }

   printf("The Result After Operation is %s ",buffer);

   return 0;
} 
