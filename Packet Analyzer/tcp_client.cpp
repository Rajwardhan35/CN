// Simple TCP client. Build: g++ tcp_client.cpp -o tcp_client
// Run: ./tcp_client 127.0.0.1     (or the server PC's IP)
#include <iostream>
#include <cstring>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
using namespace std;

int main(int argc, char* argv[]) {
    const char* ip = (argc > 1) ? argv[1] : "127.0.0.1";
    int sock = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    inet_pton(AF_INET, ip, &server.sin_addr);

    if (connect(sock, (sockaddr*)&server, sizeof(server)) < 0) {   // SYN, SYN-ACK, ACK
        perror("connect"); return 1;
    }
    cout << "Connected to " << ip << "\n";

    const char* msg = "Hello from TCP client";
    write(sock, msg, strlen(msg));

    char buf[1024] = {0};
    read(sock, buf, sizeof(buf) - 1);
    cout << "Server replied: " << buf << "\n";
    close(sock);
}
