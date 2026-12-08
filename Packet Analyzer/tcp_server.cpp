// Simple TCP server. Build: g++ tcp_server.cpp -o tcp_server   Run: ./tcp_server
#include <iostream>
#include <cstring>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
using namespace std;

int main() {
    int server = socket(AF_INET, SOCK_STREAM, 0);
    int opt = 1;
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(8080);

    if (bind(server, (sockaddr*)&addr, sizeof(addr)) < 0) { perror("bind"); return 1; }
    listen(server, 5);
    cout << "TCP server listening on port 8080...\n";

    int client = accept(server, nullptr, nullptr);     // 3-way handshake completes here
    cout << "Client connected\n";

    char buf[1024] = {0};
    int n = read(client, buf, sizeof(buf) - 1);
    cout << "Received: " << buf << " (" << n << " bytes)\n";

    const char* reply = "Hello from TCP server";
    write(client, reply, strlen(reply));

    close(client);                                      // FIN/ACK teardown
    close(server);
}
