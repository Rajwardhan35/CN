# Assignment 8 -- Single-Area OSPFv2

## Step-by-step lab execution guide

**Aim:** Configure and verify dynamic routing using OSPFv2 in a single
OSPF Area 0 using Cisco Packet Tracer.

**Source used:** `cnimp/CPT/OSPF.pkt` and `cnimp/CPT/commands.md` from
the supplied `cnimp` project.

------------------------------------------------------------------------

## 1. Open the provided Packet Tracer file

1.  Open Cisco Packet Tracer.
2.  Select **File → Open**.
3.  Open `cnimp/CPT/OSPF.pkt`.
4.  Confirm that the topology contains three routers, three switches and
    six PCs.
5.  Save a working copy using **File → Save As**, for example
    `Assignment8_OSPF.pkt`.

### Device names used in this guide

  Router in commands.md   Router in your Packet Tracer topology
  ----------------------- ---------------------------------------
  R1                      Router0
  R2                      Router1
  R3                      Router2

------------------------------------------------------------------------

## 2. PC IP address configuration in your supplied topology

The six PC screenshots you provided show these addresses:

  PC    IPv4 address     Subnet mask
  ----- ---------------- -------------------
  PC0   `10.10.10.2`     `255.255.255.192`
  PC1   `10.10.10.3`     `255.255.255.192`
  PC2   `10.10.10.66`    `255.255.255.192`
  PC3   `10.10.10.67`    `255.255.255.192`
  PC4   `10.10.10.130`   `255.255.255.192`
  PC5   `10.10.10.131`   `255.255.255.192`

To inspect a PC: click the PC → **Desktop → IP Configuration**.

Do not change these values if they already match the supplied topology.

------------------------------------------------------------------------

## 3. Router interface configuration (only if configuration is missing)

Open each router → **CLI**. Press Enter if prompted.

### Router0 (R1)

``` text
enable
configure terminal

interface gigabitEthernet 0/0
ip address 10.10.10.1 255.255.255.192
no shutdown
exit

interface gigabitEthernet 0/1
ip address 10.10.11.1 255.255.255.252
no shutdown
exit

end
write memory
```

### Router1 (R2)

``` text
enable
configure terminal

interface gigabitEthernet 0/0
ip address 10.10.10.65 255.255.255.192
no shutdown
exit

interface gigabitEthernet 0/1
ip address 10.10.11.2 255.255.255.252
no shutdown
exit

interface gigabitEthernet 0/2
ip address 10.10.11.5 255.255.255.252
no shutdown
exit

end
write memory
```

### Router2 (R3)

``` text
enable
configure terminal

interface gigabitEthernet 0/0
ip address 10.10.10.129 255.255.255.192
no shutdown
exit

interface gigabitEthernet 0/1
ip address 10.10.11.6 255.255.255.252
no shutdown
exit

end
write memory
```

------------------------------------------------------------------------

## 4. Configure OSPF routing (only if OSPF configuration is missing)

The supplied `commands.md` uses OSPF process ID `1` and Area `0`.

### Router0 (R1)

``` text
enable
configure terminal

router ospf 1
network 10.10.10.0 0.0.0.63 area 0
network 10.10.11.0 0.0.0.3 area 0

end
write memory
```

### Router1 (R2)

``` text
enable
configure terminal

router ospf 1
network 10.10.10.64 0.0.0.63 area 0
network 10.10.11.0 0.0.0.3 area 0
network 10.10.11.4 0.0.0.3 area 0

end
write memory
```

### Router2 (R3)

``` text
enable
configure terminal

router ospf 1
network 10.10.10.128 0.0.0.63 area 0
network 10.10.11.4 0.0.0.3 area 0

end
write memory
```

### Wildcard masks in the source

The supplied commands use:

-   Subnet mask `255.255.255.192` → wildcard mask `0.0.0.63`
-   Subnet mask `255.255.255.252` → wildcard mask `0.0.0.3`

------------------------------------------------------------------------

## 5. Verify the routers

Run these commands in the router CLI:

``` text
show ip interface brief
show ip route
show ip protocols
show ip ospf neighbor
show running-config
show ip ospf interface brief
show startup-config
```

What to check:

-   `show ip interface brief`: configured interface addresses and
    status.
-   `show ip route`: routing table; OSPF-learned routes are marked with
    `O`.
-   `show ip protocols`: configured routing protocol information.
-   `show ip ospf neighbor`: OSPF neighboring routers; established
    neighbors should reach `FULL`.
-   `show running-config`: current configuration.
-   `show ip ospf interface brief`: interfaces participating in OSPF.
-   `show startup-config`: saved configuration.

------------------------------------------------------------------------

## 6. Test connectivity using the exact ping tests in commands.md

Open the PC → **Desktop → Command Prompt**.

### From PC1

``` text
ping 10.10.10.66
ping 10.10.10.130
```

### From PC2

``` text
ping 10.10.10.2
ping 10.10.10.130
```

### From PC3

``` text
ping 10.10.10.2
ping 10.10.10.66
```

A successful test displays replies from the destination IP address. If
the first ping times out, run the same ping again and check the result.

------------------------------------------------------------------------

## 7. Lab exam procedure when using the same preconfigured OSPF.pkt file

If the examiner permits use of the supplied preconfigured file:

1.  Open `OSPF.pkt`.
2.  Show the three-router topology.
3.  Show the PC IP configuration if requested.
4.  On each router, run `show ip interface brief`.
5.  Run `show ip ospf neighbor` to show neighbor state.
6.  Run `show ip route` to show learned OSPF routes.
7.  Run the ping tests listed in Section 6.
8.  Save the working Packet Tracer file.

**Do not re-enter interface or OSPF configuration commands when the
existing configuration is already present and working.** If the examiner
asks you to configure the network from scratch, use Sections 3 and 4.

------------------------------------------------------------------------

## 8. Quick viva questions

**1. What is OSPF?**\
Open Shortest Path First, a dynamic routing protocol.

**2. What is Area 0?**\
The OSPF backbone area.

**3. Which algorithm does OSPF use?**\
Dijkstra's Shortest Path First algorithm.

**4. What is a wildcard mask?**\
The inverse of the subnet mask, used in OSPF network statements to
identify matching addresses.

**5. What does `no shutdown` do?**\
Enables a router interface.

**6. What does `show ip ospf neighbor` display?**\
OSPF neighboring routers and their adjacency state.

**7. What does `FULL` mean?**\
The OSPF neighbor adjacency is fully established.

**8. What does `O` mean in the routing table?**\
The route was learned through OSPF.

**9. What does `write memory` do?**\
Saves the running configuration to startup configuration.

------------------------------------------------------------------------

## 9. Final practical checklist

-   [ ] Open `OSPF.pkt`.
-   [ ] Confirm the three routers and six PCs are present.
-   [ ] Check PC IP addresses if requested.
-   [ ] Check router interfaces.
-   [ ] Check OSPF neighbors.
-   [ ] Check OSPF routes.
-   [ ] Run the required ping tests.
-   [ ] Save the Packet Tracer file.

**Source note:** Router interface addresses, OSPF network statements,
verification commands and PC ping tests above are taken from
`cnimp/CPT/commands.md`. The six PC IP addresses in Section 2 are
transcribed from the screenshots of your supplied `OSPF.pkt` topology.
The source `commands.md` does not list PC IP configuration commands.
