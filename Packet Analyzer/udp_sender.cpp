// Simple UDP sender. Build: g++ udp_sender.cpp -o udp_sender
// Run: ./udp_sender 127.0.0.1     (or the receiver PC's IP)
#include <iostream>
#include <cstring>
#include <string>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
using namespace std;

int main(int argc, char* argv[]) {
    const char* ip = (argc > 1) ? argv[1] : "127.0.0.1";
    int sock = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in dest{};
    dest.sin_family = AF_INET;
    dest.sin_port = htons(9090);
    inet_pton(AF_INET, ip, &dest.sin_addr);

    for (int i = 1; i <= 5; i++) {
        string msg = "Hello from UDP sender #" + to_string(i);
        sendto(sock, msg.c_str(), msg.size(), 0, (sockaddr*)&dest, sizeof(dest));
        cout << "Sent: " << msg << "\n";
        sleep(1);
    }
    close(sock);
}
