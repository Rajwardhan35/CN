// Windows TCP client using Winsock. Connects to port 8080.
// Run: tcp_client.exe <server-IPv4> (default 127.0.0.1)
// Build: cl /EHsc tcp_client.cpp Ws2_32.lib
#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include <winsock2.h>
#include <ws2tcpip.h>
#include <iostream>
#include <string>
#pragma comment(lib, "Ws2_32.lib")
static bool sendAll(SOCKET s, const char* data, int length) {
    int sent = 0; while (sent < length) { int n = send(s, data + sent, length - sent, 0); if (n == SOCKET_ERROR || n == 0) return false; sent += n; } return true;
}
int main(int argc, char** argv) {
    const char* ip = argc > 1 ? argv[1] : "127.0.0.1";
    WSADATA wsa{}; int rc = WSAStartup(MAKEWORD(2, 2), &wsa); if (rc != 0) { std::cerr << "WSAStartup failed: " << rc << '\n'; return 1; }
    sockaddr_in server{}; server.sin_family = AF_INET; server.sin_port = htons(8080);
    if (InetPtonA(AF_INET, ip, &server.sin_addr) != 1) { std::cerr << "Invalid IPv4 address.\n"; WSACleanup(); return 1; }
    SOCKET s = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (s == INVALID_SOCKET) { std::cerr << "socket failed: " << WSAGetLastError() << '\n'; WSACleanup(); return 1; }
    if (connect(s, reinterpret_cast<sockaddr*>(&server), sizeof(server)) == SOCKET_ERROR) { std::cerr << "connect failed: " << WSAGetLastError() << '\n'; closesocket(s); WSACleanup(); return 1; }
    std::cout << "Connected to " << ip << ":8080\n";
    const std::string message = "Hello from Windows TCP client";
    if (!sendAll(s, message.data(), static_cast<int>(message.size()))) { std::cerr << "send failed: " << WSAGetLastError() << '\n'; closesocket(s); WSACleanup(); return 1; }
    shutdown(s, SD_SEND);
    char buffer[1024]; int n = recv(s, buffer, sizeof(buffer), 0);
    if (n == SOCKET_ERROR) std::cerr << "recv failed: " << WSAGetLastError() << '\n';
    else if (n == 0) std::cout << "Server closed without a reply.\n";
    else { std::cout << "Server replied: "; std::cout.write(buffer, n); std::cout << '\n'; }
    closesocket(s); WSACleanup(); return 0;
}
