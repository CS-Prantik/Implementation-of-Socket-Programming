#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <pcap/pcap.h>

pcap_t *handle = NULL;
pcap_if_t *alldevs = NULL;

void stopCapture(int signum)
{
    printf("\nStopping Capture...\n");
    if (alldevs)
        pcap_freealldevs(alldevs);
    if (handle)
        pcap_close(handle);

    exit(0);
}

void packetHandler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet)
{
    static int count = 0;

    printf("Packet #%d captured (%d bytes)\n", ++count, header->len);
}

int main()
{
    char errbuff[PCAP_ERRBUF_SIZE];
    char inputname[50];
    pcap_if_t *dev;

    int status = pcap_findalldevs(&alldevs, errbuff);
    if (status != 0 || alldevs == NULL)
    {
        fprintf(stderr, "Error finding devices: %s\n", errbuff);
        return 1;
    }

    printf("Available interfaces:\n");
    for (dev = alldevs; dev; dev = dev->next)
    {
        printf(" - %s\n", dev->name);
    }

    printf("Enter Interface name to capture: ");
    scanf("%49s", inputname);

    for (dev = alldevs; dev; dev = dev->next)
    {
        if (strcmp(dev->name, inputname) == 0)
            break;
    }

    if (dev == NULL)
    {
        printf("Interface not found.\n");
        pcap_freealldevs(alldevs);
        return 1;
    }

    handle = pcap_open_live(dev->name, 65535, 1, 1000, errbuff);
    if (handle == NULL)
    {
        fprintf(stderr, "Error opening interface: %s\n", errbuff);
        pcap_freealldevs(alldevs);
        return 1;
    }

    signal(SIGINT, stopCapture);  // Ctrl+C
    signal(SIGTSTP, stopCapture); // Ctrl+Z

    printf("\nCapturing packets on %s ... Press Ctrl+C to stop.\n", dev->name);
    pcap_loop(handle, 0, packetHandler, NULL);

    // Cleanup (normally unreachable if loop continues until Ctrl+C)
    pcap_freealldevs(alldevs);
    pcap_close(handle);

    return 0;
}
