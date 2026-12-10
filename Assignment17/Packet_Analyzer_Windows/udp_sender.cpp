// Windows UDP sender using Winsock. Sends five messages to UDP port 9090.
// Run: udp_sender.exe <receiver-IPv4> (default 127.0.0.1)
// Build: cl /EHsc udp_sender.cpp Ws2_32.lib
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <iostream>
#include <string>
#pragma comment(lib, "Ws2_32.lib")
int main(int argc, char** argv) {
    const char* ip = argc > 1 ? argv[1] : "127.0.0.1";
    WSADATA wsa{}; int rc = WSAStartup(MAKEWORD(2, 2), &wsa); if (rc != 0) { std::cerr << "WSAStartup failed: " << rc << '\n'; return 1; }
    sockaddr_in dest{}; dest.sin_family = AF_INET; dest.sin_port = htons(9090);
    if (InetPtonA(AF_INET, ip, &dest.sin_addr) != 1) { std::cerr << "Invalid IPv4 address.\n"; WSACleanup(); return 1; }
    SOCKET s = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (s == INVALID_SOCKET) { std::cerr << "socket failed: " << WSAGetLastError() << '\n'; WSACleanup(); return 1; }
    for (int i = 1; i <= 5; ++i) {
        std::string msg = "Hello from Windows UDP sender #" + std::to_string(i);
        int n = sendto(s, msg.data(), static_cast<int>(msg.size()), 0, reinterpret_cast<sockaddr*>(&dest), sizeof(dest));
        if (n == SOCKET_ERROR) std::cerr << "sendto failed: " << WSAGetLastError() << '\n';
        else std::cout << "Sent: " << msg << '\n';
        Sleep(1000);
    }
    closesocket(s); WSACleanup(); return 0;
}
