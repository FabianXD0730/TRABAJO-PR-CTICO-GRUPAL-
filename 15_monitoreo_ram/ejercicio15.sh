#!/bin/bash

# Monitoreo constante del uso de memoria RAM

ARCHIVO="alerta_ram.log"
LIMITE=85

echo "========================================="
echo "        MONITOREO DE MEMORIA RAM"
echo "========================================="
echo "Limite de memoria: $LIMITE%"
echo "Presione CTRL+C para detener."
echo "-----------------------------------------"

while true
do
    # Obtener porcentaje de memoria RAM utilizada
    MEMORIA=$(free | awk '/Mem:/ {printf "%.0f", (($2-$7)/$2)*100}')

    echo "Uso actual de RAM: $MEMORIA%"

    # Comprobar si supera el limite
    if [ "$MEMORIA" -gt "$LIMITE" ]; then

        echo ""
        echo "¡ALERTA! El uso de RAM supera el 85%."

        # Identificar el proceso con mayor consumo
        PROCESO=$(ps -eo pid,user,comm,%mem --sort=-%mem | awk '
        NR>1 && $2 != "root" &&
        $3 !~ /^(systemd|init|kthreadd|ksoftirqd|migration|rcu_sched|dbus-daemon)$/ {
            print $1, $3
            exit
        }')

        PID=$(echo "$PROCESO" | awk '{print $1}')
        NOMBRE=$(echo "$PROCESO" | awk '{print $2}')

        # Verificar que exista un proceso
        if [ -n "$PID" ]; then

            # Obtener fecha y hora
            FECHA=$(date '+%Y-%m-%d')
            HORA=$(date '+%H:%M:%S')

            # Guardar alerta en el archivo
            echo "$FECHA $HORA | Proceso: $NOMBRE | PID: $PID" >> "$ARCHIVO"

            echo "Proceso: $NOMBRE"
            echo "PID: $PID"

            # Preguntar al usuario durante 5 segundos
            read -r -t 5 -p "¿Desea finalizar este proceso? (s/n): " RESPUESTA

            if [[ "$RESPUESTA" == "s" || "$RESPUESTA" == "S" ]]; then

                # Finalizar el proceso
                if kill -9 "$PID" 2>/dev/null; then
                    echo "Proceso finalizado correctamente."
                else
                    echo "No se pudo finalizar el proceso."
                fi

            else
                echo "Proceso conservado. Tiempo agotado o respuesta negativa."
            fi

        else
            echo "No se encontro un proceso adecuado."
        fi

    fi

    echo "-----------------------------------------"

    # Esperar 2 segundos antes de volver a comprobar
    sleep 2
done
