// Windows TCP server using Winsock. Listens on TCP port 8080 and handles one client.
// Build: cl /EHsc tcp_server.cpp Ws2_32.lib
#include <winsock2.h>
#include <ws2tcpip.h>
#include <iostream>
#include <string>
#pragma comment(lib, "Ws2_32.lib")
static bool sendAll(SOCKET s, const char* data, int length) {
    int sent = 0; while (sent < length) { int n = send(s, data + sent, length - sent, 0); if (n == SOCKET_ERROR || n == 0) return false; sent += n; } return true;
}
int main() {
    WSADATA wsa{}; int rc = WSAStartup(MAKEWORD(2, 2), &wsa); if (rc != 0) { std::cerr << "WSAStartup failed: " << rc << '\n'; return 1; }
    SOCKET server = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (server == INVALID_SOCKET) { std::cerr << "socket failed: " << WSAGetLastError() << '\n'; WSACleanup(); return 1; }
    sockaddr_in addr{}; addr.sin_family = AF_INET; addr.sin_addr.s_addr = htonl(INADDR_ANY); addr.sin_port = htons(8080);
    if (bind(server, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) == SOCKET_ERROR) { std::cerr << "bind failed: " << WSAGetLastError() << '\n'; closesocket(server); WSACleanup(); return 1; }
    if (listen(server, SOMAXCONN) == SOCKET_ERROR) { std::cerr << "listen failed: " << WSAGetLastError() << '\n'; closesocket(server); WSACleanup(); return 1; }
    std::cout << "TCP server listening on port 8080. Waiting for one client...\n";
    SOCKET client = accept(server, nullptr, nullptr);
    if (client == INVALID_SOCKET) { std::cerr << "accept failed: " << WSAGetLastError() << '\n'; closesocket(server); WSACleanup(); return 1; }
    std::cout << "Client connected.\n";
    char buffer[1024]; std::string received; bool receiveError = false;
    while (true) {
        int n = recv(client, buffer, sizeof(buffer), 0);
        if (n == 0) break; // Client finished sending (FIN on its send side).
        if (n == SOCKET_ERROR) { std::cerr << "recv failed: " << WSAGetLastError() << '\n'; receiveError = true; break; }
        received.append(buffer, n);
    }
    if (!receiveError && !received.empty()) {
        std::cout << "Received (" << received.size() << " bytes): " << received << '\n';
        const std::string reply = "Hello from Windows TCP server";
        if (!sendAll(client, reply.data(), static_cast<int>(reply.size()))) std::cerr << "send failed: " << WSAGetLastError() << '\n';
        else std::cout << "Reply sent.\n";
    } else if (received.empty() && !receiveError) std::cout << "Client closed the connection without sending data.\n";
    shutdown(client, SD_BOTH); closesocket(client); closesocket(server); WSACleanup(); return 0;
}
