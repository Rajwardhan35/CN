// Sends five custom IPv4 packets (IP protocol 253) using Winsock raw sockets.
// Run from an Administrator terminal: ip_sender.exe <destination-IPv4>
#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <iostream>
#include <cstring>
#pragma comment(lib, "Ws2_32.lib")
#pragma pack(push, 1)
struct IPv4Header { unsigned char versionIhl, tos; unsigned short totalLength, identification, fragmentOffset; unsigned char ttl, protocol; unsigned short checksum; unsigned int source, destination; };
#pragma pack(pop)
static unsigned short checksum(const unsigned char* data, int length) {
    unsigned long sum = 0;
    for (int i = 0; i + 1 < length; i += 2) sum += (unsigned(data[i]) << 8) | data[i + 1];
    if (length & 1) sum += unsigned(data[length - 1]) << 8;
    while (sum >> 16) sum = (sum & 0xFFFF) + (sum >> 16);
    return htons(static_cast<unsigned short>(~sum));
}
int main(int argc, char** argv) {
    if (argc != 2) { std::cerr << "Usage: ip_sender.exe <destination-IPv4>\n"; return 1; }
    WSADATA wsa{}; if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) { std::cerr << "WSAStartup failed.\n"; return 1; }
    sockaddr_in dest{}; dest.sin_family = AF_INET;
    if (InetPtonA(AF_INET, argv[1], &dest.sin_addr) != 1) { std::cerr << "Invalid IPv4 address.\n"; WSACleanup(); return 1; }
    SOCKET s = socket(AF_INET, SOCK_RAW, IPPROTO_RAW);
    if (s == INVALID_SOCKET) { std::cerr << "Raw socket creation failed (" << WSAGetLastError() << "). Run as Administrator; check Windows raw-socket restrictions.\n"; WSACleanup(); return 1; }
    BOOL includeHeader = TRUE;
    if (setsockopt(s, IPPROTO_IP, IP_HDRINCL, reinterpret_cast<const char*>(&includeHeader), sizeof(includeHeader)) == SOCKET_ERROR) {
        std::cerr << "IP_HDRINCL failed: " << WSAGetLastError() << '\n'; closesocket(s); WSACleanup(); return 1;
    }
    // Determine the local source address selected by Windows for this destination.
    SOCKET routeProbe = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (routeProbe == INVALID_SOCKET || connect(routeProbe, reinterpret_cast<sockaddr*>(&dest), sizeof(dest)) == SOCKET_ERROR) {
        std::cerr << "Could not determine the route/source address: " << WSAGetLastError() << '\n';
        if (routeProbe != INVALID_SOCKET) closesocket(routeProbe); closesocket(s); WSACleanup(); return 1;
    }
    sockaddr_in local{}; int localLen = sizeof(local);
    if (getsockname(routeProbe, reinterpret_cast<sockaddr*>(&local), &localLen) == SOCKET_ERROR) {
        std::cerr << "getsockname failed: " << WSAGetLastError() << '\n'; closesocket(routeProbe); closesocket(s); WSACleanup(); return 1;
    }
    closesocket(routeProbe);
    const char payload[] = "Hello from Windows IP sender";
    unsigned char packet[sizeof(IPv4Header) + sizeof(payload) - 1]{};
    auto* ip = reinterpret_cast<IPv4Header*>(packet);
    ip->versionIhl = 0x45; ip->tos = 0; ip->totalLength = htons(sizeof(packet)); ip->identification = htons(54321);
    ip->fragmentOffset = 0; ip->ttl = 64; ip->protocol = 253; ip->checksum = 0; ip->source = local.sin_addr.s_addr; ip->destination = dest.sin_addr.s_addr;
    std::memcpy(packet + sizeof(IPv4Header), payload, sizeof(payload) - 1);
    ip->checksum = checksum(packet, sizeof(IPv4Header));
    for (int i = 1; i <= 5; ++i) {
        int n = sendto(s, reinterpret_cast<const char*>(packet), sizeof(packet), 0, reinterpret_cast<sockaddr*>(&dest), sizeof(dest));
        if (n == SOCKET_ERROR) std::cerr << "sendto failed: " << WSAGetLastError() << '\n';
        else std::cout << "IP packet " << i << " sent to " << argv[1] << " (protocol 253).\n";
        Sleep(1000);
    }
    closesocket(s); WSACleanup(); return 0;
}
