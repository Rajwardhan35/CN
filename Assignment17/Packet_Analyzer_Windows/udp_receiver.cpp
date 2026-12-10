// Windows UDP receiver using Winsock. Listens on UDP port 9090.
// Build: cl /EHsc udp_receiver.cpp Ws2_32.lib
#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include <winsock2.h>
#include <ws2tcpip.h>
#include <iostream>
#pragma comment(lib, "Ws2_32.lib")
int main() {
    WSADATA wsa{}; int rc = WSAStartup(MAKEWORD(2, 2), &wsa); if (rc != 0) { std::cerr << "WSAStartup failed: " << rc << '\n'; return 1; }
    SOCKET s = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (s == INVALID_SOCKET) { std::cerr << "socket failed: " << WSAGetLastError() << '\n'; WSACleanup(); return 1; }
    sockaddr_in local{}; local.sin_family = AF_INET; local.sin_addr.s_addr = htonl(INADDR_ANY); local.sin_port = htons(9090);
    if (bind(s, reinterpret_cast<sockaddr*>(&local), sizeof(local)) == SOCKET_ERROR) { std::cerr << "bind failed: " << WSAGetLastError() << '\n'; closesocket(s); WSACleanup(); return 1; }
    std::cout << "UDP receiver listening on port 9090. Press Ctrl+C to stop.\n";
    char buffer[2048];
    while (true) {
        sockaddr_in from{}; int fromLen = sizeof(from);
        int n = recvfrom(s, buffer, sizeof(buffer), 0, reinterpret_cast<sockaddr*>(&from), &fromLen);
        if (n == SOCKET_ERROR) { std::cerr << "recvfrom failed: " << WSAGetLastError() << '\n'; break; }
        char ip[INET_ADDRSTRLEN]{}; InetNtopA(AF_INET, &from.sin_addr, ip, sizeof(ip));
        std::cout << "From " << ip << ':' << ntohs(from.sin_port) << " -> "; std::cout.write(buffer, n); std::cout << '\n';
    }
    closesocket(s); WSACleanup(); return 0;
}
