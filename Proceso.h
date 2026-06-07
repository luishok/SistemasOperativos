#ifndef PROCESO_H // Buenas prácticas de C++: evitar inclusiones múltiples
#define PROCESO_H

#include <cstdlib>

enum EstadoProceso {
    NUEVO,       // Recién creado, aún no entra a la memoria
    LISTO,       // En la cola, esperando que le den la CPU
    EJECUTANDO,  // Actualmente usando la CPU
    BLOQUEADO,   // Haciendo Entrada/Salida (E/S)
    TERMINADO    // Ya terminó toda su ejecución
};

enum TipoAlgoritmo { 
    FCFS, 
    SJF, 
    ALEATORIO, 
    PRIORIDAD, 
    ROUND_ROBIN, 
    SRTF, 
    PRIORIDAD_EXPULSIVA
 };


struct Proceso {
    int pid;                // Identificador único del proceso
    int tiempoLlegada;      // En qué "tick" o momento llega al sistema
    int rafagaCPU;          // Cuánto tiempo total de CPU necesita (Burst time)
    int rafagaIO;           // Cuánto tiempo de E/S necesita (IO burst time)
    int prioridad;          // Prioridad (ej. 1 a 5, donde 1 es la más alta)
    
    int tiempoRestanteCPU;  // Cuánto tiempo de CPU le falta por ejecutar
    EstadoProceso estado;   // Estado actual del proceso
    
    // Variables para las estadísticas finales
    int tiempoEspera;       // Tiempo que pasa en la cola de LISTOS
    int tiempoBloqueado;    // Tiempo que pasa en estado BLOQUEADO
    int tiempoRestanteIO; 
};

#endif