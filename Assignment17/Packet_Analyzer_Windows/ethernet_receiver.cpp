// Windows Ethernet frame receiver using Npcap. Run elevated if capture permission requires it.
// Run: ethernet_receiver.exe "\\Device\\NPF_{ADAPTER-GUID}"
#include <pcap.h>
#include <iostream>
#include <iomanip>
#include <cstring>
#pragma comment(lib, "wpcap.lib")
#pragma comment(lib, "Packet.lib")

static void printMac(const char* label, const unsigned char* p) {
    std::cout << label << std::hex << std::setfill('0')
              << std::setw(2) << (unsigned)p[0] << ':' << std::setw(2) << (unsigned)p[1] << ':'
              << std::setw(2) << (unsigned)p[2] << ':' << std::setw(2) << (unsigned)p[3] << ':'
              << std::setw(2) << (unsigned)p[4] << ':' << std::setw(2) << (unsigned)p[5]
              << std::dec << '\n';
}
int main(int argc, char** argv) {
    if (argc != 2) { std::cerr << "Usage: ethernet_receiver.exe <Npcap-device-name>\n"; return 1; }
    char err[PCAP_ERRBUF_SIZE]{}; pcap_t* h = pcap_open_live(argv[1], 65536, 1, 1000, err);
    if (!h) { std::cerr << "pcap_open_live: " << err << '\n'; return 1; }
    if (pcap_datalink(h) != DLT_EN10MB) { std::cerr << "Adapter does not provide Ethernet frames.\n"; pcap_close(h); return 1; }
    bpf_program fp{};
    if (pcap_compile(h, &fp, "ether proto 0x88b5", 1, PCAP_NETMASK_UNKNOWN) < 0 || pcap_setfilter(h, &fp) < 0) {
        std::cerr << "Could not install capture filter: " << pcap_geterr(h) << '\n'; pcap_freecode(&fp); pcap_close(h); return 1;
    }
    pcap_freecode(&fp); std::cout << "Waiting for Ethernet frames (EtherType 0x88B5). Press Ctrl+C to stop.\n";
    pcap_pkthdr* header = nullptr; const u_char* packet = nullptr;
    while (true) {
        int rc = pcap_next_ex(h, &header, &packet);
        if (rc == 0) continue;
        if (rc == -1) { std::cerr << "Capture error: " << pcap_geterr(h) << '\n'; break; }
        if (rc == -2) break;
        if (header->caplen < 14) continue;
        std::cout << "\n--- Ethernet frame: " << header->len << " bytes ---\n";
        printMac("Destination MAC: ", packet); printMac("Source MAC     : ", packet + 6);
        unsigned type = (unsigned(packet[12]) << 8) | packet[13];
        std::cout << "EtherType      : 0x" << std::hex << type << std::dec << '\n';
        std::cout << "Payload        : ";
        for (unsigned i = 14; i < header->caplen; ++i) {
            unsigned char c = packet[i]; if (c >= 32 && c <= 126) std::cout << char(c); else std::cout << '.';
        }
        std::cout << '\n';
    }
    pcap_close(h); return 0;
}
