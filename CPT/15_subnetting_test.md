# Assignment 15 – Subnetting and IP Addressing Test

## Aim
Implement subnetting and test IP addressing schemes using Cisco Packet Tracer.

## Project file
Open this file from the CN repository:

`CPT/18_subnetting.pkt`

## Step 1: Open the project
1. Start Cisco Packet Tracer.
2. Select **File → Open**.
3. Open `18_subnetting.pkt`.
4. Wait for the topology to load. The supplied topology contains one router, two switches and four PCs.

## Step 2: Check the IP settings on each PC
For each PC:
1. Click the PC.
2. Open **Desktop → IP Configuration**.
3. Note its IPv4 address, subnet mask and default gateway.
4. Do not change the existing values unless your instructor asks you to configure them.

### Values confirmed from the provided screenshots

| Device | IPv4 address | Subnet mask | Default gateway |
|---|---|---|---|
| PC0(1)(1) | `11.10.10.9` | `255.0.0.0` | `11.10.10.13` |
| PC1(1)(1) | `11.10.10.10` | `255.0.0.0` | `11.10.10.13` |
| PC2(1)(1) | Check in IP Configuration | Check in IP Configuration | Check in IP Configuration |
| PC3(1)(1) | Check in IP Configuration | Check in IP Configuration | Check in IP Configuration |

The screenshots supplied so far confirm PC0 and PC1 only. Read PC2 and PC3 from the actual Packet Tracer file; do not assume their addresses.

## Step 3: Check the router interfaces
1. Click Router0.
2. Open the **CLI** tab.
3. Press Enter if needed.
4. Run:

```text
enable
show ip interface brief
```

Check which router interfaces have IP addresses and are up. The PC0 and PC1 screenshots show their configured default gateway as `11.10.10.13`.

## Step 4: Test PC0 to PC1
1. Click PC0.
2. Open **Desktop → Command Prompt**.
3. Run:

```text
ipconfig
ping 11.10.10.10
```

`11.10.10.10` is PC1's confirmed IPv4 address.

A successful reply confirms that PC0 can reach PC1.

## Step 5: Test the other PCs
First, read the IPv4 addresses of PC2 and PC3 from **Desktop → IP Configuration**.

Then, from PC0's Command Prompt, test each one using its actual displayed address:

```text
ping <PC2-IPv4-address>
ping <PC3-IPv4-address>
```

You can also test in the reverse direction from the other PCs if required.

## Step 6: What to show during the practical
1. Open `18_subnetting.pkt` and show the topology.
2. Open the PC IP Configuration windows and show the IP address, subnet mask and default gateway.
3. Show Router0's interface status using `show ip interface brief`.
4. Show the successful PC-to-PC ping results.

## If a ping fails
Check these items before changing anything:
1. Confirm both PCs have an IP address and subnet mask.
2. Confirm the default gateway shown on each PC.
3. On Router0, run `show ip interface brief` and check that the relevant interfaces are up.
4. Check the cable/link indicators in the topology.
5. Recheck that you typed the destination PC's actual IP address.

## Important
This guide uses the addresses visible in the screenshots supplied for this topology. PC2 and PC3 addresses have not yet been shown, so they are intentionally left for you to read from Packet Tracer. The repository experiment statement asks for subnetting and IP-addressing tests; it does not provide a written IP allocation table for this `.pkt` file.
