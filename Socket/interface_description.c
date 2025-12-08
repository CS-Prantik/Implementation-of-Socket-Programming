#include <stdio.h>
#include <pcap/pcap.h>
int main()
{
     struct pcap_if *listdev,*iterate;
     char errbuff[PCAP_ERRBUF_SIZE]={'\0'};

     int retval=pcap_findalldevs(&listdev,errbuff);

     if(retval<0 ||(listdev==NULL))
     {
         perror("Error in findalldevs");
         return retval;
     }

     printf("All the available interfaces are\n");

     for(iterate=listdev;iterate;iterate=iterate->next)
     {
        printf("Name        : %-15s\n", iterate->name);
        printf("Description : %s\n", iterate->description ? iterate->description : "No description");
        printf("Flags       : ");

        if(iterate->flags && PCAP_IF_UP)
         printf("UP\n");

        if(iterate->flags &&  PCAP_IF_RUNNING)
         printf("Running\n");

       if(iterate->flags && PCAP_IF_LOOPBACK)
         printf("Loopback\n");

       if(iterate->flags && PCAP_IF_WIRELESS)
         printf("Wireless\n");

       if(iterate->flags && PCAP_IF_CONNECTION_STATUS)
       printf("Connected\n");
     }

     pcap_freealldevs(listdev);

      return 0;
}
