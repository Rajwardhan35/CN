// Simple UDP receiver. Build: g++ udp_receiver.cpp -o udp_receiver   Run: ./udp_receiver
#include <iostream>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
using namespace std;

int main() {
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(9090);

    if (bind(sock, (sockaddr*)&addr, sizeof(addr)) < 0) { perror("bind"); return 1; }
    cout << "UDP receiver listening on port 9090...\n";

    char buf[1024];
    while (true) {
        sockaddr_in from{};
        socklen_t len = sizeof(from);
        int n = recvfrom(sock, buf, sizeof(buf) - 1, 0, (sockaddr*)&from, &len);
        if (n < 0) break;
        buf[n] = '\0';
        cout << "From " << inet_ntoa(from.sin_addr) << ":" << ntohs(from.sin_port)
             << " -> " << buf << "\n";
    }
}
