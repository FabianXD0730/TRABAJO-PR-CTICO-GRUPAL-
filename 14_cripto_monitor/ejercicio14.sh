#!/bin/bash

# Verificar argumentos
if [ $# -ne 2 ]; then
    echo "Uso: $0 bitcoin|ethereum cantidad"
    exit 1
fi

CRIPTO=$(echo "$1" | tr '[:upper:]' '[:lower:]')
CANTIDAD=$2

# Validar criptomoneda
if [ "$CRIPTO" != "bitcoin" ] && [ "$CRIPTO" != "ethereum" ]; then
    echo "Error: Ingrese bitcoin o ethereum."
    exit 1
fi

# Validar cantidad
if ! [[ "$CANTIDAD" =~ ^[0-9]+([.][0-9]+)?$ ]]; then
    echo "Error: La cantidad debe ser numerica."
    exit 1
fi

# Identificadores para CoinGecko
if [ "$CRIPTO" = "bitcoin" ]; then
    ID="bitcoin"
else
    ID="ethereum"
fi

# Variables para almacenar el precio anterior
PRECIO_ANTERIOR=""

# Colores
VERDE='\033[0;32m'
ROJO='\033[0;31m'
RESET='\033[0m'

echo "Monitoreando $CRIPTO..."
echo "Cantidad: $CANTIDAD"
echo "Presione CTRL+C para detener."
echo "-----------------------------------------"

# Bucle infinito
while true
do
    # Consultar API de CoinGecko
    RESPUESTA=$(curl -s "https://api.coingecko.com/api/v3/simple/price?ids=$ID&vs_currencies=usd")

    # Extraer precio
    PRECIO=$(echo "$RESPUESTA" | grep -oE '"usd":[0-9.]+' | head -n 1 | cut -d: -f2)

    # Comprobar respuesta
    if [ -z "$PRECIO" ]; then
        echo "Error al consultar la API."
    else
        # Calcular valor total
        VALOR=$(awk -v c="$CANTIDAD" -v p="$PRECIO" 'BEGIN {printf "%.2f", c*p}')

        echo ""
        echo "Fecha: $(date '+%H:%M:%S')"
        echo "Precio actual: $PRECIO USD"
        echo "Valor de $CANTIDAD $CRIPTO: $VALOR USD"

        # Comparar precios
        if [ -n "$PRECIO_ANTERIOR" ]; then
            COMPARACION=$(awk -v a="$PRECIO_ANTERIOR" -v b="$PRECIO" 'BEGIN {print (b>a)?1:(b<a)?-1:0}')

            if [ "$COMPARACION" -eq 1 ]; then
                echo -e "${VERDE}El precio SUBIO.${RESET}"
            elif [ "$COMPARACION" -eq -1 ]; then
                echo -e "${ROJO}El precio BAJO.${RESET}"
            else
                echo "El precio se mantuvo igual."
            fi
        fi

        PRECIO_ANTERIOR=$PRECIO
    fi

    echo "-----------------------------------------"

    # Esperar 10 segundos
    sleep 10
done
