# Assignment 17 – Windows Packet Analyzer (C++ / Wireshark)

These are Windows rewrites of the eight programs in the original `Packet Analyzer` folder. They retain the original demonstrations:

- Ethernet: broadcast frame with experimental EtherType `0x88B5` (Npcap)
- IP: IPv4 packet with experimental IP protocol `253` (Winsock raw socket sender; Npcap receiver)
- TCP: client/server on port `8080` (Winsock)
- UDP: sender/receiver on port `9090` (Winsock)

**Important:** The Ethernet and IP capture programs use Npcap. The TCP and UDP programs use the Windows Winsock API. These are Windows-native programs; Ubuntu/WSL is not required.

## 1. Install the required software

1. Install Wireshark for Windows. During installation, install Npcap when prompted.
2. Download and extract the **Npcap SDK** from the official Npcap site. The SDK folder should contain `Include\pcap.h` and `Lib\x64\wpcap.lib` / `Packet.lib`.
3. Install **Visual Studio Build Tools** and select **Desktop development with C++** (MSVC compiler and Windows SDK).
4. Open **Developer PowerShell for VS** (or launch VS Code from that environment so `cl.exe` is available).

The code is standard C++ plus Windows SDK/Npcap APIs. MSVC is the recommended compiler for the Npcap `.lib` import libraries. A regular MinGW `g++` installation alone is not sufficient for the Npcap programs.

## 2. Build the TCP and UDP programs

Open a Developer PowerShell terminal in this folder:

```powershell
cl /EHsc tcp_server.cpp Ws2_32.lib
cl /EHsc tcp_client.cpp Ws2_32.lib
cl /EHsc udp_receiver.cpp Ws2_32.lib
cl /EHsc udp_sender.cpp Ws2_32.lib
```

This creates `tcp_server.exe`, `tcp_client.exe`, `udp_receiver.exe`, and `udp_sender.exe`.

## 3. Build the Ethernet and IP packet programs

Set `$NpcapSdk` below to the folder where you extracted the Npcap SDK. For example, if it is `C:\npcap-sdk`:

```powershell
$NpcapSdk = 'C:\npcap-sdk'
cl /EHsc /I "$NpcapSdk\Include" ethernet_sender.cpp /link /LIBPATH:"$NpcapSdk\Lib\x64" wpcap.lib Packet.lib Iphlpapi.lib Ws2_32.lib
cl /EHsc /I "$NpcapSdk\Include" ethernet_receiver.cpp /link /LIBPATH:"$NpcapSdk\Lib\x64" wpcap.lib Packet.lib Ws2_32.lib
cl /EHsc /I "$NpcapSdk\Include" ip_receiver.cpp /link /LIBPATH:"$NpcapSdk\Lib\x64" wpcap.lib Packet.lib Ws2_32.lib
cl /EHsc ip_sender.cpp Ws2_32.lib
```

If the SDK's library folder is named differently, use the folder that contains `wpcap.lib` and `Packet.lib`. Use `x86` libraries only with an x86 compiler; use `x64` libraries with an x64 compiler.

## 4. Find the Npcap adapter name

In the same terminal, run:

```powershell
.\ethernet_sender.exe --list
```

The program prints Npcap device names, usually in this form:

```text
\\Device\\NPF_{XXXXXXXX-XXXX-XXXX-XXXX-XXXXXXXXXXXX}
```

Copy the complete device name for your **wired Ethernet adapter**. Use the same adapter name for the Ethernet and IP receivers/sender. Do not type the example GUID; use the exact one printed on your computer.

## 5. Run Ethernet demonstration

Open two Developer PowerShell terminals in this folder. Run the receiver first (use the exact Npcap device name from step 4):

```powershell
.\ethernet_receiver.exe "\\Device\\NPF_{YOUR-ADAPTER-GUID}"
```

In the second terminal:

```powershell
.\ethernet_sender.exe "\\Device\\NPF_{YOUR-ADAPTER-GUID}"
```

The sender sends five broadcast Ethernet frames with EtherType `0x88B5`. The receiver prints destination MAC, source MAC, EtherType and payload. Run the terminals as Administrator if Npcap reports a permission/access error.

Wireshark display filter:

```text
eth.type == 0x88b5
```

## 6. Run IP demonstration

On the receiving computer, run the IP receiver in an elevated terminal:

```powershell
.\ip_receiver.exe "\\Device\\NPF_{YOUR-ADAPTER-GUID}"
```

On the sending computer, open an elevated terminal and send to the receiving computer's IPv4 address:

```powershell
.\ip_sender.exe 192.168.1.20
```

Replace `192.168.1.20` with the receiver computer's actual IPv4 address (find it using `ipconfig`). The sender transmits five IPv4 packets using protocol number `253`.

Wireshark display filter:

```text
ip.proto == 253
```

**Raw-socket note:** Windows may restrict raw-socket operations depending on Windows version, security policy, endpoint protection, or privileges. Run the sender as Administrator. If Windows rejects raw socket creation or transmission, retain the Npcap capture for analysis and report the exact Windows error; do not silently substitute a different protocol.

## 7. Run TCP demonstration

For a same-computer test, open two terminals. Start the server first:

```powershell
.\tcp_server.exe
```

In the second terminal:

```powershell
.\tcp_client.exe 127.0.0.1
```

For two computers, start the server on computer 2 and run the client on computer 1 using computer 2's actual IPv4 address. Allow TCP port `8080` through Windows Firewall on the server if prompted/required.

Wireshark display filter:

```text
tcp.port == 8080
```

## 8. Run UDP demonstration

Start the receiver first:

```powershell
.\udp_receiver.exe
```

In a second terminal:

```powershell
.\udp_sender.exe 127.0.0.1
```

For two computers, use the receiver computer's IPv4 address instead of `127.0.0.1`. Allow UDP port `9090` through Windows Firewall if required.

Wireshark display filter:

```text
udp.port == 9090
```

## 9. What to show in the practical

| Packet | Wireshark filter | Header fields to inspect |
|---|---|---|
| Ethernet | `eth.type == 0x88b5` | Destination MAC, Source MAC, Type |
| IP | `ip.proto == 253` | Version, Header Length, Total Length, Identification, TTL, Protocol, Source IP, Destination IP |
| TCP | `tcp.port == 8080` | Source Port, Destination Port, Sequence Number, Acknowledgment Number, Flags, Window |
| UDP | `udp.port == 9090` | Source Port, Destination Port, Length, Checksum |

## Notes / limitations

- Assignment 17 specifies a **wired network**. Use a physical Ethernet adapter connected to the LAN. Wi-Fi adapters may not support arbitrary custom Ethernet frame injection.
- For Ethernet broadcast frames to be visible to another computer, both devices must be on the same Layer-2 LAN and the switch/NIC must pass the broadcast frame. Some managed networks or endpoint security products may filter unusual EtherTypes.
- The Ethernet receiver and IP receiver capture on the selected adapter. They do not need to be run on the same computer as the sender; for a two-computer demonstration, run the receiver on the destination computer.
- The TCP server handles one client per run, matching the original simple demonstration. The UDP receiver continues until stopped with Ctrl+C.
- Windows Firewall may ask for permission. Permit the program only on your trusted private lab network.
- These programs are provided as source code. The build commands depend on the installed MSVC and Npcap SDK paths; no executable is included because those dependencies are specific to the Windows machine.
