// Sends a hand-built IPv4 packet using experimental protocol number 253
// Build: g++ ip_sender.cpp -o ip_sender
// Run  : sudo ./ip_sender 127.0.0.1        (capture on "lo" in Wireshark)
//        sudo ./ip_sender <other-pc-ip>    (capture on your LAN interface)
#include <iostream>
#include <cstring>
#include <netinet/ip.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
using namespace std;

int main(int argc, char* argv[]) {
    if (argc < 2) { cout << "Usage: sudo ./ip_sender <dest_ip>\n"; return 1; }

    int sock = socket(AF_INET, SOCK_RAW, IPPROTO_RAW);   // IPPROTO_RAW => we supply the IP header
    if (sock < 0) { perror("socket"); return 1; }

    char packet[128] = {0};
    iphdr* ip = (iphdr*)packet;
    const char* data = "Hello from IP sender";
    int dataLen = strlen(data);

    ip->version  = 4;
    ip->ihl      = 5;                       // 5 * 4 = 20 bytes
    ip->tos      = 0;
    ip->tot_len  = htons(sizeof(iphdr) + dataLen);
    ip->id       = htons(54321);
    ip->frag_off = 0;
    ip->ttl      = 64;
    ip->protocol = 253;                     // experimental protocol (no TCP/UDP)
    ip->check    = 0;                       // kernel fills checksum
    ip->saddr    = 0;                       // 0 => kernel fills in our source IP
    ip->daddr    = inet_addr(argv[1]);
    memcpy(packet + sizeof(iphdr), data, dataLen);

    sockaddr_in dest{};
    dest.sin_family = AF_INET;
    dest.sin_addr.s_addr = ip->daddr;

    for (int i = 0; i < 5; i++) {
        if (sendto(sock, packet, sizeof(iphdr) + dataLen, 0, (sockaddr*)&dest, sizeof(dest)) < 0)
            perror("sendto");
        else
            cout << "IP packet " << i + 1 << " sent to " << argv[1] << "\n";
        sleep(1);
    }
    close(sock);
}
