// Captures IPv4 packets with protocol 253 using Npcap (Ethernet adapter capture).
// Run: ip_receiver.exe "\\Device\\NPF_{ADAPTER-GUID}"
#include <pcap.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <iostream>
#include <cstring>
#pragma comment(lib, "wpcap.lib")
#pragma comment(lib, "Packet.lib")
#pragma comment(lib, "Ws2_32.lib")
static unsigned short be16(const unsigned char* p) { return (unsigned(p[0]) << 8) | p[1]; }
int main(int argc, char** argv) {
    if (argc != 2) { std::cerr << "Usage: ip_receiver.exe <Npcap-device-name>\n"; return 1; }
    char err[PCAP_ERRBUF_SIZE]{}; pcap_t* h = pcap_open_live(argv[1], 65536, 1, 1000, err);
    if (!h) { std::cerr << "pcap_open_live: " << err << '\n'; return 1; }
    if (pcap_datalink(h) != DLT_EN10MB) { std::cerr << "This program expects an Ethernet (DLT_EN10MB) adapter.\n"; pcap_close(h); return 1; }
    bpf_program fp{};
    if (pcap_compile(h, &fp, "ip proto 253", 1, PCAP_NETMASK_UNKNOWN) < 0 || pcap_setfilter(h, &fp) < 0) {
        std::cerr << "Filter setup failed: " << pcap_geterr(h) << '\n'; pcap_freecode(&fp); pcap_close(h); return 1;
    }
    pcap_freecode(&fp); WSADATA wsa{}; WSAStartup(MAKEWORD(2, 2), &wsa);
    std::cout << "Waiting for IPv4 protocol-253 packets. Press Ctrl+C to stop.\n";
    pcap_pkthdr* ph = nullptr; const u_char* frame = nullptr;
    while (true) {
        int rc = pcap_next_ex(h, &ph, &frame); if (rc == 0) continue;
        if (rc < 0) { if (rc == -1) std::cerr << pcap_geterr(h) << '\n'; break; }
        if (ph->caplen < 14) continue;
        unsigned offset = 14; unsigned etherType = be16(frame + 12);
        if (etherType == 0x8100 || etherType == 0x88A8) { if (ph->caplen < 18) continue; etherType = be16(frame + 16); offset = 18; }
        if (etherType != 0x0800 || ph->caplen < offset + 20) continue;
        const unsigned char* ip = frame + offset; unsigned ihl = (ip[0] & 0x0F) * 4;
        if ((ip[0] >> 4) != 4 || ihl < 20 || ph->caplen < offset + ihl || ip[9] != 253) continue;
        IN_ADDR src{}, dst{}; std::memcpy(&src, ip + 12, 4); std::memcpy(&dst, ip + 16, 4);
        char srcText[INET_ADDRSTRLEN]{}, dstText[INET_ADDRSTRLEN]{}; InetNtopA(AF_INET, &src, srcText, sizeof(srcText)); InetNtopA(AF_INET, &dst, dstText, sizeof(dstText));
        unsigned total = be16(ip + 2);
        std::cout << "\n--- IPv4 packet ---\nVersion: 4\nHeader length: " << ihl << " bytes\nTotal length: " << total
                  << " bytes\nIdentification: " << be16(ip + 4) << "\nTTL: " << unsigned(ip[8])
                  << "\nProtocol: " << unsigned(ip[9]) << "\nSource IP: " << srcText << "\nDestination IP: " << dstText << '\n';
        unsigned available = ph->caplen > offset + ihl ? ph->caplen - offset - ihl : 0;
        std::cout << "Captured payload bytes: " << available << '\n';
    }
    WSACleanup(); pcap_close(h); return 0;
}
