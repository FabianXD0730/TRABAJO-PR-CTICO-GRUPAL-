#!/bin/bash
# Ejercicio 16: Virtualizacion de Windows 10 con QEMU y noVNC
qemu-img create -f qcow2 win10.qcow2 20G
qemu-system-x86_64 -m 4096 -smp 2 -cpu max -hda win10.qcow2 -cdrom win10.iso -boot d -vga std -usbdevice tablet -vnc :1 &
websockify --web=/usr/share/novnc/ 6080 localhost:5901 &
