// Sends one raw Ethernet frame with custom EtherType 0x88B5 (reserved for local experiments)
// Build: g++ ethernet_sender.cpp -o ethernet_sender
// Run  : sudo ./ethernet_sender eth0
#include <iostream>
#include <cstring>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <linux/if_packet.h>
#include <arpa/inet.h>
#include <unistd.h>
using namespace std;

int main(int argc, char* argv[]) {
    if (argc < 2) { cout << "Usage: sudo ./ethernet_sender <interface>\n"; return 1; }

    int sock = socket(AF_PACKET, SOCK_RAW, htons(0x88B5));
    if (sock < 0) { perror("socket"); return 1; }

    // Get interface index and our MAC address
    ifreq ifr{};
    strncpy(ifr.ifr_name, argv[1], IFNAMSIZ - 1);
    ioctl(sock, SIOCGIFINDEX, &ifr);
    int ifindex = ifr.ifr_ifindex;
    ioctl(sock, SIOCGIFHWADDR, &ifr);
    unsigned char srcMac[6];
    memcpy(srcMac, ifr.ifr_hwaddr.sa_data, 6);

    // Build frame: [Dest MAC 6][Src MAC 6][EtherType 2][Payload]
    unsigned char frame[60] = {0};                 // 60 = minimum Ethernet frame (without FCS)
    memset(frame, 0xFF, 6);                        // Destination: broadcast
    memcpy(frame + 6, srcMac, 6);                  // Source: our MAC
    frame[12] = 0x88; frame[13] = 0xB5;            // EtherType
    const char* msg = "Hello from Ethernet sender";
    memcpy(frame + 14, msg, strlen(msg));

    sockaddr_ll addr{};
    addr.sll_family = AF_PACKET;
    addr.sll_ifindex = ifindex;
    addr.sll_halen = 6;
    memset(addr.sll_addr, 0xFF, 6);

    for (int i = 0; i < 5; i++) {
        if (sendto(sock, frame, sizeof(frame), 0, (sockaddr*)&addr, sizeof(addr)) < 0)
            perror("sendto");
        else
            cout << "Ethernet frame " << i + 1 << " sent\n";
        sleep(1);
    }
    close(sock);
}
