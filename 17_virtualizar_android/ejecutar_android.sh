#!/bin/bash
# Ejercicio 17: Virtualizacion de Android-x86 con QEMU y noVNC
qemu-img create -f qcow2 android.qcow2 8G
qemu-system-x86_64 -m 2048 -smp 2 -cpu max -hda android.qcow2 -cdrom android-x86.iso -boot d -vga std -usbdevice tablet -vnc :1 &
websockify --web=/usr/share/novnc/ 6080 localhost:5901 &
