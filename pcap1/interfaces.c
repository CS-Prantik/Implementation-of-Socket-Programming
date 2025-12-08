#include <pcap/pcap.h>
int main()
{
    struct pcap_if *listdev,*iterate=NULL;
    char errbuff[PCAP_ERRBUF_SIZE]={'\0'};

    int retval=pcap_findalldevs(&listdev,errbuff);

    if(retval <0 ||(listdev==NULL))
    {
       perror("pcapfindalldevs\n");
       return retval;
    }

    for(iterate=listdev;iterate;iterate=iterate->next)
    {
       printf(" -%s\n",iterate->name);
    }

    pcap_freealldevs(listdev);
    return 0;
 }
