// Receives raw Ethernet frames with EtherType 0x88B5 and prints the header fields
// Build: g++ ethernet_receiver.cpp -o ethernet_receiver
// Run  : sudo ./ethernet_receiver
#include <iostream>
#include <cstdio>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
using namespace std;

void printMac(const char* label, unsigned char* m) {
    printf("%s%02x:%02x:%02x:%02x:%02x:%02x\n", label, m[0], m[1], m[2], m[3], m[4], m[5]);
}

int main() {
    int sock = socket(AF_PACKET, SOCK_RAW, htons(0x88B5));
    if (sock < 0) { perror("socket"); return 1; }
    cout << "Waiting for Ethernet frames (EtherType 0x88B5)...\n";

    unsigned char buf[2048];
    while (true) {
        int n = recv(sock, buf, sizeof(buf), 0);
        if (n < 14) continue;
        cout << "\n--- Frame received (" << n << " bytes) ---\n";
        printMac("Destination MAC: ", buf);
        printMac("Source MAC     : ", buf + 6);
        printf("EtherType      : 0x%02x%02x\n", buf[12], buf[13]);
        cout << "Payload        : " << (buf + 14) << "\n";
    }
}
