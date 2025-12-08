#include <pcap/pcap.h>
int main()
{
    struct pcap_if *listdev,*iterate=NULL;
    char errbuff[PCAP_ERRBUF_SIZE]={'\0'};
    int retval=0;

    retval=pcap_findalldevs(&listdev,errbuff);
    if(retval<0 || (listdev==NULL))
    {
        perror("pcap_findalldevs");
        return retval;
    }

    for(iterate=listdev;iterate;iterate=iterate->next)
    {
       printf("-->\t%s\n",iterate->name);
    }

    pcap_freealldevs(listdev);

    return 0;
}
