#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
int main()
{
     int server_fd;
     char buffer[1024]={0};
     struct sockaddr_in server_addr,client_addr;
     socklen_t len1=sizeof(server_addr);
     socklen_t len2=sizeof(client_addr);

     server_fd=socket(AF_INET,SOCK_DGRAM,0);

     server_addr.sin_family=AF_INET;
     server_addr.sin_port=htons(8080);
     server_addr.sin_addr.s_addr=INADDR_ANY;

     if(bind(server_fd,(struct sockaddr *)&server_addr,len1)<0)
     {
         perror("Error in binding\n");
         exit(EXIT_FAILURE);
     }

     int num1,num2;
     char ch;

    if(recvfrom(server_fd,buffer,sizeof(buffer),0,(struct sockaddr *)&client_addr,&len2)<0)
     {
          perror("Error in Receiving Message\n");
          exit(EXIT_FAILURE);
     }
     sscanf(buffer,"%d %c %d",&num1,&ch,&num2);

     float result=0;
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
               strcpy(buffer,"Error Division by zero\n");
               sendto(server_fd,buffer,sizeof(buffer),0,(struct sockaddr *)&client_addr,len2);
               close(server_fd);
               return 0;
           }
           else
           {
               result=num1/num2;
           }

           break;

           default:
           strcpy(buffer,"Invalid Operation\n");
           sendto(server_fd,buffer,sizeof(buffer),0,(struct sockaddr *)&client_addr,len2);
            close(server_fd);
           return 0;
   }
      char msg[1024]={0};
      sprintf(msg,"Result is %.2f",result);

      sendto(server_fd,msg,sizeof(msg),0,(struct sockaddr *)&client_addr,len2);
      close(server_fd);
      return 0;

}
