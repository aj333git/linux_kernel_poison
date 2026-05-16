# Linux Kernel Poison Pattern Checker

A simple Linux kernel module demonstrating memory poisoning and corruption detection using a fixed poison byte pattern.

## Overview

This module:

- Fills a structure with a poison pattern (`0xAA`)
- Simulates memory corruption
- Scans memory byte-by-byte
- Detects corrupted bytes
- Prints corruption details using kernel logs

Useful for learning:

- Linux kernel modules
- Memory debugging
- Poison pattern techniques
- Kernel logging
- ELF/module inspection tools

---

## Source Code

File: `poison_check.c`

The module creates a structure:

```c
struct my_object {
    int x;
    int y;
};

make
sudo /usr/src/linux-headers-$(uname -r)/scripts/sign-file sha256 ~/kernel_keys/MOK.key ~/kernel_keys/MOK.crt poison_check.ko

sudo insmod poison_check.ko
lsmod | grep poison

dmesg | tail -20

dmesg -w

dmesg | grep POISON

lsmod

nm poison_check.ko

readelf -a poison_check.ko

time sudo insmod poison_check.ko

top

sudo perf list

objdump -d poison_check.ko
