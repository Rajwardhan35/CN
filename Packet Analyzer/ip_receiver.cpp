// Receives IPv4 packets with protocol 253 and prints the IP header fields
// Build: g++ ip_receiver.cpp -o ip_receiver
// Run  : sudo ./ip_receiver
#include <iostream>
#include <netinet/ip.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
using namespace std;

int main() {
    int sock = socket(AF_INET, SOCK_RAW, 253);
    if (sock < 0) { perror("socket"); return 1; }
    cout << "Waiting for IP packets (protocol 253)...\n";

    char buf[2048];
    while (true) {
        int n = recv(sock, buf, sizeof(buf) - 1, 0);
        if (n < (int)sizeof(iphdr)) continue;
        iphdr* ip = (iphdr*)buf;
        int hdrLen = ip->ihl * 4;
        buf[n] = '\0';

        cout << "\n--- IP packet received ---\n";
        cout << "Version     : " << (int)ip->version << "\n";
        cout << "Header len  : " << hdrLen << " bytes\n";
        cout << "Total len   : " << ntohs(ip->tot_len) << "\n";
        cout << "ID          : " << ntohs(ip->id) << "\n";
        cout << "TTL         : " << (int)ip->ttl << "\n";
        cout << "Protocol    : " << (int)ip->protocol << "\n";
        cout << "Source IP   : " << inet_ntoa(*(in_addr*)&ip->saddr) << "\n";
        cout << "Dest IP     : " << inet_ntoa(*(in_addr*)&ip->daddr) << "\n";
        cout << "Payload     : " << (buf + hdrLen) << "\n";
    }
}
