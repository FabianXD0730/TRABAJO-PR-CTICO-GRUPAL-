# SIS-133 - Trabajo Práctico Grupal (Procesos e Hilos)
**Universidad Católica Boliviana "San Pablo" – Ingeniería de Sistemas**

## Estructura del Repositorio
- `01_procesos_hijos/ejercicio1.c`: Creación de 3 procesos hijos, espera aleatoria y códigos de salida.
- `02_tuberias_promedio/ejercicio2.c`: Comunicación bidireccional mediante dos tuberías (`pipe`) para cálculo de promedio.
- `03_primos_mutex/ejercicio3.c`: Conteo paralelo de primos en 10 millones de enteros con 4 hilos y `pthread_mutex_t`.
- `04_estacionamiento_semaforo/ejercicio4.c`: Simulación de estacionamiento (3 plazas, 8 autos) con `sem_t`.
- `05_fork_exec/ejercicio5.c`: Creación de 4 procesos con `fork()` y ejecución de comandos mediante `execlp`.
- `06_pi_leibniz/ejercicio6.cpp`: Aproximación de $\pi$ por Serie de Leibniz con 4 hilos en C++.
- `07_procesos_hilos_fecha_busqueda/ejercicio7.c`: Dos procesos hijos con 2 hilos cada uno (registro de fecha y búsqueda paralela > 20s).
- `08_buffer_circular/ejercicio8.c`: Buffer circular de tamaño 5 con 2 productores, 2 consumidores, 2 semáforos y mutex.
- `09_slotmap_ansi/ejercicio9.cpp`: Optimizador de memoria `SlotMap` genérico (`insert`, `erase`, `get`, `destroy`) con visualizador ANSI.
