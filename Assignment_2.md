# Computer Networks -- Assignment 2

## Step-by-step practical guide: Small network setup and networking commands

### Aim

Set up a small wired/wireless network of 2--4 computers, assign unique
IP addresses, test connectivity, practise networking commands, and
configure switch ports using Cisco Packet Tracer.

------------------------------------------------------------------------

## Part A -- Create a wired LAN in Cisco Packet Tracer

### 1. Start Packet Tracer

1.  Open Cisco Packet Tracer.
2.  Select **File → New**.
3.  Save your work later as `Assignment2.pkt`.

### 2. Add devices

Add: - 1 Cisco 2960 switch - 3 PCs (PC0, PC1 and PC2)

### 3. Connect the PCs to the switch

1.  Click **Connections** (lightning icon).
2.  Select **Copper Straight-Through**.
3.  Connect:
    -   PC0 FastEthernet0 → Switch0 FastEthernet0/1
    -   PC1 FastEthernet0 → Switch0 FastEthernet0/2
    -   PC2 FastEthernet0 → Switch0 FastEthernet0/3
4.  Wait for the link indicators to turn green.

### 4. Assign IP addresses

For each PC, click **PC → Desktop → IP Configuration** and enter:

  PC    IPv4 address   Subnet mask     Default gateway
  ----- -------------- --------------- -----------------
  PC0   192.168.1.1    255.255.255.0   Leave blank
  PC1   192.168.1.2    255.255.255.0   Leave blank
  PC2   192.168.1.3    255.255.255.0   Leave blank

For this same-subnet, switch-only network, a default gateway is not
needed.

### 5. Test connectivity

1.  Click **PC0 → Desktop → Command Prompt**.

2.  Run:

    ``` text
    ping 192.168.1.2
    ping 192.168.1.3
    ```

3.  A successful test shows `Reply from ...`.

4.  If the first ping times out, run it again; Packet Tracer may first
    need to resolve the MAC address using ARP.

### 6. Save the topology

Select **File → Save As** and save it as `Assignment2.pkt`.

------------------------------------------------------------------------

## Part B -- Practise networking commands in Windows

### 1. Open the terminal

1.  On Windows, open **Command Prompt** or **PowerShell**.
2.  Run the commands below one at a time.

### 2. Commands and their purpose

  -----------------------------------------------------------------------
  Command                             Purpose
  ----------------------------------- -----------------------------------
  `ipconfig`                          Shows basic IP configuration

  `ipconfig /all`                     Shows detailed adapter, IP, MAC and
                                      DHCP information

  `ping google.com`                   Tests reachability to a host

  `pathping google.com`               Examines the route and packet loss

  `arp -a`                            Displays the local ARP cache

  `netstat -an`                       Displays network connections and
                                      listening ports numerically

  `nbtstat -n`                        Displays local NetBIOS names, if
                                      NetBIOS is enabled

  `nslookup google.com`               Queries DNS for a domain

  `route print`                       Displays the computer's routing
                                      table

  `tracert google.com`                Shows the route (hops) toward a
                                      destination

  `nmap <IP-address>`                 Scans a host; requires Nmap to be
                                      installed and permission to scan
  -----------------------------------------------------------------------

### 3. Run the commands

Copy and execute each command:

``` powershell
ipconfig
ipconfig /all
ping google.com
pathping google.com
arp -a
netstat -an
nbtstat -n
nslookup google.com
route print
tracert google.com
```

If Nmap is installed, scan only a device/network you are authorized to
test:

``` powershell
nmap 192.168.1.1
```

Replace the sample address with the correct target IP in your lab.

**Notes:** - `ping` and DNS commands require a working network
connection for external destinations. - `pathping` may take some time to
finish. - `nbtstat -n` may show no names if NetBIOS is not enabled; this
does not necessarily mean the network is faulty. - Nmap is an additional
tool and may not be installed on the lab computer.

------------------------------------------------------------------------

## Part C -- Basic switch configuration in Packet Tracer

1.  Click **Switch0 → CLI**.
2.  Press Enter.
3.  Enter:

``` text
enable
configure terminal
hostname S1
interface fastEthernet 0/1
description Connected_to_PC0
no shutdown
exit
end
show interfaces status
```

To save the switch configuration:

``` text
write memory
```

The switch ports used by the PCs should show as connected/up after the
links become active.

------------------------------------------------------------------------

## Part D -- Wireless LAN (if the examiner asks)

1.  Add an Access Point and wireless-capable laptops/PCs in Packet
    Tracer.
2.  Configure the access point with an SSID, for example `CN_Lab`.
3.  Configure wireless security/password if required by the practical.
4.  Connect each laptop to the configured SSID.
5.  Assign unique IP addresses in the same subnet, for example:
    -   Laptop0: `192.168.1.10`
    -   Laptop1: `192.168.1.11`
    -   Subnet mask: `255.255.255.0`
6.  Test connectivity with `ping` between the laptops.

The exact access-point menus can vary by Packet Tracer device model.

------------------------------------------------------------------------

## Observation table

  Device   IP address    Subnet mask
  -------- ------------- ---------------
  PC0      192.168.1.1   255.255.255.0
  PC1      192.168.1.2   255.255.255.0
  PC2      192.168.1.3   255.255.255.0

### Result

A small LAN was created in Cisco Packet Tracer, unique IP addresses were
assigned, connectivity was tested using `ping`, and the required
networking commands and basic switch configuration were practised.

------------------------------------------------------------------------

## Quick viva questions

**1. What is a LAN?**\
A Local Area Network connects devices within a limited area, such as a
lab or office.

**2. What is a switch?**\
A switch connects devices in a LAN and forwards frames using MAC
addresses.

**3. What is a router?**\
A router forwards packets between different networks.

**4. What is an IP address?**\
A logical address used to identify a device on an IP network.

**5. What is a MAC address?**\
A link-layer hardware address assigned to a network interface.

**6. What does ping do?**\
It tests whether a destination can be reached using ICMP Echo messages.

**7. What is DNS?**\
The Domain Name System translates domain names into IP addresses and can
provide reverse lookups.

**8. What is ARP?**\
Address Resolution Protocol maps an IPv4 address to a MAC address on a
local network.

**9. What is DHCP?**\
Dynamic Host Configuration Protocol automatically provides IP
configuration to clients.

**10. What is a default gateway?**\
The router address a host uses to send traffic to destinations outside
its local subnet.

------------------------------------------------------------------------

## Lab-exam checklist

-   [ ] Open Packet Tracer and create a new topology.
-   [ ] Add one switch and three PCs.
-   [ ] Connect each PC to a separate switch port using Copper
    Straight-Through.
-   [ ] Assign unique IP addresses and the same subnet mask.
-   [ ] Ping the other PCs and verify replies.
-   [ ] Save `Assignment2.pkt`.
-   [ ] Run the listed networking commands in Windows.
-   [ ] Configure the switch hostname and inspect port status.
-   [ ] Demonstrate the wireless part if it is specifically asked.

**Exam reminder:** The IP addresses above are an example for a three-PC
practice network. If the examiner gives a different network or number of
computers, use the addresses and requirements given in the question.
