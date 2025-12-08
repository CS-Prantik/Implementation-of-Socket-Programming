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
    socklen_t len1=sizeof(server_addr);
    socklen_t len2=sizeof(client_addr);

    server_fd=socket(AF_INET,SOCK_STREAM,0);

    server_addr.sin_family=AF_INET;
    server_addr.sin_port=htons(8080);
    server_addr.sin_addr.s_addr=INADDR_ANY;

   if(bind(server_fd,(struct sockaddr *)&server_addr,len1)<0)
   {
      perror("Error in binding\n");
      exit(EXIT_FAILURE);
   }

   listen(server_fd,5);
   printf("Server is listening\n");

   client_fd=accept(server_fd,(struct sockaddr *)&client_addr,&len2); 
   if(client_fd<0)
   {
      perror("Error in Accepting\n");
      exit(EXIT_FAILURE);
   }

    read(client_fd,buffer,sizeof(buffer));

    int num1,num2;
    char ch; 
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

       case '*':
       result=num1*num2;
       break;

       case '/':
       if(num2==0)
       {
          strcpy(buffer,"Error Divison by zero");
          send(client_fd,buffer,sizeof(buffer),0);
          close(server_fd);
          close(client_fd);
          return 0;
       }
       else
       result=(float)num1/num2;

       break;

      default:
      strcpy(buffer,"Invalid Operation");
      send(client_fd,buffer,sizeof(buffer),0);
      close(server_fd);
      close(client_fd);
      return 0;
} 
    char msg[1024];
    sprintf(msg,"Result %.2f",result);

    send(client_fd,msg,sizeof(msg),0);

    close(server_fd);
    close(client_fd);

    return 0;
}
