#!/bin/bash

# Identificar el sistema operativo mediante TTL

echo "========================================="
echo "     IDENTIFICADOR DE SISTEMA OPERATIVO"
echo "========================================="

# Solicitar la direccion IP
read -p "Ingrese la direccion IP del servidor: " IP

# Ejecutar ping y obtener el TTL
RESULTADO=$(ping -c 1 -W 3 "$IP" 2>/dev/null)

# Extraer el valor TTL
TTL=$(echo "$RESULTADO" | grep -oE 'ttl=[0-9]+' | head -n 1 | cut -d= -f2)

# Comprobar si se obtuvo un TTL
if [ -z "$TTL" ]; then
    echo "No se pudo obtener respuesta del servidor."
    exit 1
fi

echo ""
echo "Direccion IP: $IP"
echo "Valor TTL: $TTL"

# Identificar el sistema operativo
if [ "$TTL" -le 64 ]; then
    echo "Sistema operativo probable: Linux / Unix"
elif [ "$TTL" -le 128 ]; then
    echo "Sistema operativo probable: Windows"
else
    echo "Sistema operativo probable: Dispositivo con TTL inicial 255"
fi

echo "========================================="
