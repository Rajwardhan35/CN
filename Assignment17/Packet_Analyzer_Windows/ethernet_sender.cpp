// Windows Ethernet frame sender using Npcap.
// Build with MSVC (Developer PowerShell): see README.md
// Run: ethernet_sender.exe "\\Device\\NPF_{ADAPTER-GUID}"
#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include <winsock2.h>
#include <windows.h>
#include <iphlpapi.h>
#include <pcap.h>
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <cstring>
#pragma comment(lib, "wpcap.lib")
#pragma comment(lib, "Packet.lib")
#pragma comment(lib, "Iphlpapi.lib")

static bool getAdapterMac(const std::string& device, unsigned char mac[6]) {
    const size_t left = device.find('{'), right = device.find('}');
    if (left == std::string::npos || right == std::string::npos || right <= left) return false;
    std::string wanted = device.substr(left + 1, right - left - 1);
    ULONG bytes = 15 * 1024;
    std::vector<unsigned char> storage(bytes);
    auto* adapters = reinterpret_cast<IP_ADAPTER_ADDRESSES*>(storage.data());
    ULONG rc = GetAdaptersAddresses(AF_UNSPEC, GAA_FLAG_SKIP_ANYCAST | GAA_FLAG_SKIP_MULTICAST | GAA_FLAG_SKIP_DNS_SERVER, nullptr, adapters, &bytes);
    if (rc == ERROR_BUFFER_OVERFLOW) {
        storage.resize(bytes); adapters = reinterpret_cast<IP_ADAPTER_ADDRESSES*>(storage.data());
        rc = GetAdaptersAddresses(AF_UNSPEC, GAA_FLAG_SKIP_ANYCAST | GAA_FLAG_SKIP_MULTICAST | GAA_FLAG_SKIP_DNS_SERVER, nullptr, adapters, &bytes);
    }
    if (rc != NO_ERROR) return false;
    for (auto* a = adapters; a; a = a->Next) {
        if (a->AdapterName && _stricmp(a->AdapterName, wanted.c_str()) == 0 && a->PhysicalAddressLength >= 6) {
            std::memcpy(mac, a->PhysicalAddress, 6); return true;
        }
    }
    return false;
}

int main(int argc, char** argv) {
    if (argc != 2) { std::cerr << "Usage: ethernet_sender.exe <Npcap-device-name>\nRun with --list to see adapters.\n"; return 1; }
    if (std::string(argv[1]) == "--list") {
        pcap_if_t* all = nullptr;
        if (pcap_findalldevs(&all, nullptr) == -1) { std::cerr << pcap_geterr(nullptr) << '\n'; return 1; }
        for (auto* d = all; d; d = d->next) std::cout << d->name << "  " << (d->description ? d->description : "") << '\n';
        pcap_freealldevs(all); return 0;
    }
    char err[PCAP_ERRBUF_SIZE]{};
    pcap_t* handle = pcap_open_live(argv[1], 65536, 1, 1000, err);
    if (!handle) { std::cerr << "pcap_open_live: " << err << '\n'; return 1; }
    if (pcap_datalink(handle) != DLT_EN10MB) { std::cerr << "Selected adapter does not provide Ethernet headers.\n"; pcap_close(handle); return 1; }
    unsigned char src[6]{};
    if (!getAdapterMac(argv[1], src)) { std::cerr << "Could not obtain this adapter's MAC address. Select a physical Ethernet/Wi-Fi adapter.\n"; pcap_close(handle); return 1; }
    unsigned char frame[60]{};
    std::memset(frame, 0xFF, 6); std::memcpy(frame + 6, src, 6);
    frame[12] = 0x88; frame[13] = 0xB5;
    const char* message = "Hello from Windows Ethernet sender";
    std::memcpy(frame + 14, message, std::strlen(message));
    for (int i = 1; i <= 5; ++i) {
        if (pcap_sendpacket(handle, frame, sizeof(frame)) != 0) std::cerr << "Send failed: " << pcap_geterr(handle) << '\n';
        else std::cout << "Ethernet frame " << i << " sent (EtherType 0x88B5).\n";
        Sleep(1000);
    }
    pcap_close(handle); return 0;
}
