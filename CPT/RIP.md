# Assignment 9 – Dynamic Routing Deployment using RIP

## Aim
Deploy dynamic routing using RIP in Cisco Packet Tracer.

## Files to use
Open `cnimp-main/CPT/RIP.pkt`.

The RIP configuration below is copied from the repository's `CPT/commands.md`. The ping tests are added as practical connectivity checks, like the ones used for Assignment 8.

## Step 1: Open the Packet Tracer file
1. Open Cisco Packet Tracer.
2. Open `CPT/RIP.pkt`.
3. Identify the three routers: R1, R2 and R3, and the PCs connected to them.

## Step 2: Configure R1 (Router0)

Open Router0 → CLI and enter:

```text
enable
configure terminal
router rip
version 2
no auto-summary
network 10.0.0.0
passive-interface gigabitEthernet 0/0
exit
end
```

## Step 3: Configure R2 (Router1)

Open Router1 → CLI and enter:

```text
enable
configure terminal
router rip
version 2
no auto-summary
network 10.0.0.0
passive-interface gigabitEthernet 0/0
exit
end
```

## Step 4: Configure R3 (Router2)

Open Router2 → CLI and enter:

```text
enable
configure terminal
router rip
version 2
no auto-summary
network 10.0.0.0
passive-interface gigabitEthernet 0/0
exit
end
```

## Step 5: Verify RIP

On each router, enter:

```text
show ip protocols
show ip route
```

Check:
- `Routing Protocol is "rip"` appears in the protocol output.
- RIP version 2 is being used.
- RIP-learned routes appear with the letter `R` in the routing table.

## Step 6: Test connectivity using ping

Use the PCs in the supplied RIP topology. The following addresses match the three LAN networks shown in the RIP routing table/topology used for this practical. If your PC IPs differ, ping the actual IP addresses shown on your PCs instead.

| PC | IP address |
|---|---|
| PC0 | 10.10.10.2 |
| PC1 | 10.10.10.3 |
| PC2 | 10.10.10.66 |
| PC3 | 10.10.10.67 |
| PC4 | 10.10.10.130 |
| PC5 | 10.10.10.131 |

Open **PC → Desktop → Command Prompt** and run the tests:

**From PC1 (10.10.10.3):**
```text
ping 10.10.10.66
ping 10.10.10.130
```

**From PC2 (10.10.10.66):**
```text
ping 10.10.10.2
ping 10.10.10.130
```

**From PC3 (10.10.10.67):**
```text
ping 10.10.10.2
ping 10.10.10.66
```

Successful replies show that devices on different LANs can communicate through the routers. If a ping fails, first check the PC IP address, subnet mask, default gateway, router interfaces and RIP routes.

## Step 7: What to show in the lab exam

1. Show the RIP topology from `RIP.pkt`.
2. Show the RIP configuration on R1, R2 and R3.
3. Run `show ip protocols`.
4. Run `show ip route` and point out routes marked `R`.
5. Run the ping tests between PCs on different LANs.

## Meaning of the RIP commands

| Command | Purpose |
|---|---|
| `router rip` | Enters RIP configuration mode. |
| `version 2` | Configures RIP Version 2. |
| `no auto-summary` | Disables automatic route summarization. |
| `network 10.0.0.0` | Enables RIP on interfaces in the 10.0.0.0 major network. |
| `passive-interface gigabitEthernet 0/0` | Prevents RIP updates from being sent out G0/0. |
| `show ip protocols` | Displays routing protocol configuration. |
| `show ip route` | Displays the routing table. |

## Short viva questions

**1. What is RIP?**  
RIP stands for Routing Information Protocol. It is a dynamic routing protocol.

**2. Which version is configured?**  
RIP Version 2.

**3. What metric does RIP use?**  
Hop count.

**4. What does `R` mean in `show ip route`?**  
The route was learned through RIP.

**5. Which command displays the routing table?**  
`show ip route`.

**6. Which command displays RIP configuration details?**  
`show ip protocols`.

**7. What is the purpose of `passive-interface`?**  
It prevents routing updates from being sent through the specified interface.
