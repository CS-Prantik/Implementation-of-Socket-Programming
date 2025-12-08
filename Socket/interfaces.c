
#include <pcap/pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>

pcap_t *handle = NULL;
pcap_if_t *allDevs = NULL;

/* Handle Ctrl+C / Ctrl+Z */
void stopCapture(int signum)
{
    printf("\nStopping capture...\n");
    pcap_freealldevs(allDevs);
    if (handle)
        pcap_close(handle);
    exit(0);
}

/* Packet callback */
void packetHandler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet)
{
    static int count = 0;
    printf("Packet #%d, Length: %d bytes\n", ++count, header->len);
}

int main()
{
    int status;
    char errbuf[PCAP_ERRBUF_SIZE];
    char inputName[50];
    pcap_if_t *dev;

    /* Get list of interfaces */
    status = pcap_findalldevs(&allDevs, errbuf);
    if (status != 0 || allDevs == NULL)
    {
        printf("Error finding devices: %s\n", errbuf);
        return 1;
    }

    /* Display all interfaces */
    printf("Available Interfaces:\n");
    for (dev = allDevs; dev; dev = dev->next)
        printf(" - %s\n", dev->name);

    /* Get user input */
    printf("\nEnter interface name to capture: ");
    scanf("%s", inputName);

    /* Find matching device */
    for (dev = allDevs; dev; dev = dev->next)
    {
        if (strcmp(dev->name, inputName) == 0)
            break;
    }

    if (dev == NULL)
    {
        printf("Interface not found.\n");
        pcap_freealldevs(allDevs);
        return 1;
    }

    /* Open selected interface */
    handle = pcap_open_live(dev->name, 65535, 1, 1000, errbuf);
    if (handle == NULL)
    {
        printf("Error opening interface: %s\n", errbuf);
        pcap_freealldevs(allDevs);
        return 1;
    }

    /* Capture until stopped */
    signal(SIGINT, stopCapture);   // Ctrl+C  
    signal(SIGTSTP, stopCapture);  // Ctrl+Z  

    printf("\nCapturing packets on %s ... Press Ctrl+C to stop.\n", dev->name);
    pcap_loop(handle, 0, packetHandler, NULL);

    /* Cleanup */
    pcap_freealldevs(allDevs);
    pcap_close(handle);

    return 0;
}
