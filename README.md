# SIS-133 - Trabajo Práctico Grupal (Procesos, Hilos y Bash Linux)
**Universidad Católica Boliviana "San Pablo" – Ingeniería de Sistemas**

## Parte 1: Procesos, Hilos y Sincronización (C / C++)
- `01_procesos_hijos/ejercicio1.c`: Creación de 3 procesos hijos, espera aleatoria y códigos de salida.
- `02_tuberias_promedio/ejercicio2.c`: Comunicación bidireccional mediante dos tuberías (`pipe`) para cálculo de promedio.
- `03_primos_mutex/ejercicio3.c`: Conteo paralelo de primos en 10 millones de enteros con 4 hilos y `pthread_mutex_t`.
- `04_estacionamiento_semaforo/ejercicio4.c`: Simulación de estacionamiento (3 plazas, 8 autos) con `sem_t`.
- `05_fork_exec/ejercicio5.c`: Creación de 4 procesos con `fork()` y ejecución de comandos mediante `execlp`.
- `06_pi_leibniz/ejercicio6.cpp`: Aproximación de $\pi$ por Serie de Leibniz con 4 hilos en C++.
- `07_procesos_hilos_fecha_busqueda/ejercicio7.c`: Dos procesos hijos con 2 hilos cada uno (registro de fecha y búsqueda paralela > 20s).
- `08_buffer_circular/ejercicio8.c`: Buffer circular de tamaño 5 con 2 productores, 2 consumidores, 2 semáforos y mutex.
- `09_slotmap_ansi/ejercicio9.cpp`: Optimizador de memoria `SlotMap` genérico (`insert`, `erase`, `get`, `destroy`) con visualizador ANSI.

## Parte 2: Administración y Scripting en Bash Linux
- **Ejercicio 10**: Configuración de entorno Zsh, Powerlevel10k, Neovim y plugins (`bat`, `lsd`, `sudo`, `zsh-autosuggestions`, `zsh-syntax-highlighting`).
- **Ejercicio 11**: Creación de grupos (`dev`, `design`, `IA`) y usuarios asociados en Linux.
- `12_estructura_permisos/ejercicio12.sh`: Generación automatizada de estructura de directorios, archivos, propietarios, grupos y ACL (`setfacl`).
- `13_detectar_so_ttl/ejercicio13.sh`: Detección de sistema operativo remoto mediante análisis del valor TTL en `ping`.
* `14_cripto_monitor/ejercicio14.sh` : Monitor en tiempo real de cotización de criptomonedas con actualización periódica en consola.
* `15_monitoreo_ram/ejercicio15.sh` : Supervisión de memoria RAM disponible y registro automático en `alerta_ram.log`.
* `16_virtualizar_windows/ejecutar_win10.sh` : Virtualización de Windows 10 mediante QEMU y acceso gráfico web con noVNC.
* `17_virtualizar_android/ejecutar_android.sh` : Virtualización de Android-x86 mediante QEMU y acceso gráfico web con noVNC.
