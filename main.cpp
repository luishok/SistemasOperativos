//LUIS ORDOÑEZ 2952062 Algoritmos de planificación de procesos

#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <sstream>
#include <fstream>
#include "Proceso.h"

using namespace std;


//Genera un proceso aleatorio con tiempo de llegada, ráfagas de CPU y E/S, y prioridad. El ID se pasa como parámetro para asegurar unicidad.
Proceso generarProcesoAleatorio(int id) {
    Proceso p;
    p.pid = id;
    p.tiempoLlegada = rand() % 10;
    p.rafagaCPU = (rand() % 10) + 1;
    p.rafagaIO = (rand() % 5);
    p.prioridad = (rand() % 5) + 1;
    p.tiempoRestanteCPU = p.rafagaCPU;
    p.estado = NUEVO;
    p.tiempoEspera = 0;
    p.tiempoBloqueado = 0;
    p.tiempoRestanteIO = p.rafagaIO;
    return p;
}

// Pasamos las colas por referencia para no usar globales
void gestionarLlegadas(int tickActual, vector<Proceso*>& colaNuevos, vector<Proceso*>& colaListos) {
    for (int i = colaNuevos.size() - 1; i >= 0; i--) {
        if (colaNuevos[i]->tiempoLlegada == tickActual) {
            colaNuevos[i]->estado = LISTO;
            colaListos.push_back(colaNuevos[i]);
            colaNuevos.erase(colaNuevos.begin() + i);
        }
    }
}


// Función para despachar un proceso según el algoritmo seleccionado
Proceso* despacharProceso(vector<Proceso*>& colaListos, TipoAlgoritmo algoritmo) {
    if (colaListos.empty()) return nullptr;
    int indiceElegido = 0;

    switch (algoritmo) {
        case FCFS:
        case ROUND_ROBIN:
            indiceElegido = 0; 
            break;
        case SJF:
            for (size_t i = 1; i < colaListos.size(); i++) {
                if (colaListos[i]->rafagaCPU < colaListos[indiceElegido]->rafagaCPU) indiceElegido = i;
            }
            break;
        case PRIORIDAD:
        case PRIORIDAD_EXPULSIVA:
            for (size_t i = 1; i < colaListos.size(); i++) {
                if (colaListos[i]->prioridad < colaListos[indiceElegido]->prioridad) indiceElegido = i;
            }
            break;
        case ALEATORIO:
            indiceElegido = rand() % colaListos.size();
            break;
        case SRTF:
            for (size_t i = 1; i < colaListos.size(); i++) {
                if (colaListos[i]->tiempoRestanteCPU < colaListos[indiceElegido]->tiempoRestanteCPU) indiceElegido = i;
            }
            break;
    }

    Proceso* procesoElegido = colaListos[indiceElegido];
    colaListos.erase(colaListos.begin() + indiceElegido);
    procesoElegido->estado = EJECUTANDO;
    return procesoElegido;
}


// Simulación principal que ejecuta el algoritmo seleccionado y genera un JSON con el historial de estados
string ejecutarSimulacion(TipoAlgoritmo algoritmoActual, vector<Proceso> procesosBase) {
    vector<Proceso*> colaNuevos, colaListos, colaBloqueados, colaTerminados;
    
    for(auto p : procesosBase) {
        colaNuevos.push_back(new Proceso(p));
    }

    stringstream json;
    json << "[\n";
    
    int tickActual = 0;
    int maxTicks = 40;
    Proceso* cpuActual = nullptr;
    int quantum = 3;
    int ticksCreaQuantum = 0;


    //BUcle principal de la simulación
    while(tickActual <= maxTicks) {
        gestionarLlegadas(tickActual, colaNuevos, colaListos); 

        string logMsj = "CPU Inactiva. Esperando procesos..."; 
        
        // Bloqueados
        for (int i = colaBloqueados.size() - 1; i >= 0; i--) {
            colaBloqueados[i]->tiempoRestanteIO--;
            if (colaBloqueados[i]->tiempoRestanteIO <= 0) {
                logMsj = "PID " + to_string(colaBloqueados[i]->pid) + " termino E/S y volvio a Listos.";
                colaBloqueados[i]->estado = LISTO;
                colaListos.push_back(colaBloqueados[i]);
                colaBloqueados.erase(colaBloqueados.begin() + i);
            }
        }

        // Expulsión
        if (cpuActual != nullptr) {
            bool expulsar = false;
            string causa = "";
            
            if (algoritmoActual == ROUND_ROBIN) {
                ticksCreaQuantum++;
                if (ticksCreaQuantum >= quantum && !colaListos.empty()) { expulsar = true; causa = "Fin de Quantum"; }
            } else if (algoritmoActual == SRTF) {
                for (auto p : colaListos) {
                    if (p->tiempoRestanteCPU < cpuActual->tiempoRestanteCPU) { expulsar = true; causa = "Proceso mas corto detectado"; break;  }
                }
            } else if (algoritmoActual == PRIORIDAD_EXPULSIVA) {
                for (auto p : colaListos) {
                    if (p->prioridad < cpuActual->prioridad) { expulsar = true; causa = "Mayor prioridad detectada"; break; }
                }
            }

            if (expulsar) {
                logMsj = "PID " + to_string(cpuActual->pid) + " expulsado por: " + causa;
                cpuActual->estado = LISTO;
                colaListos.push_back(cpuActual);
                cpuActual = nullptr;
            }
        }

        // Ejecución
        if (cpuActual != nullptr) {
            cpuActual->tiempoRestanteCPU--;
            logMsj = "PID " + to_string(cpuActual->pid) + " ejecutando en CPU (" + to_string(cpuActual->tiempoRestanteCPU) + " ticks restantes).";
            
            if (cpuActual->tiempoRestanteIO > 0 && cpuActual->tiempoRestanteCPU == cpuActual->rafagaCPU / 2) {
                logMsj = "PID " + to_string(cpuActual->pid) + " solicito E/S y se bloqueo.";
                cpuActual->estado = BLOQUEADO;
                colaBloqueados.push_back(cpuActual);
                cpuActual = nullptr;
            }
            else if (cpuActual->tiempoRestanteCPU <= 0) {
                logMsj = "PID " + to_string(cpuActual->pid) + " ha terminado su ejecucion.";
                cpuActual->estado = TERMINADO;
                colaTerminados.push_back(cpuActual);
                cpuActual = nullptr; 
            }
        }

        // Planificador
        if (cpuActual == nullptr && !colaListos.empty()) {
            TipoAlgoritmo algoDespacho = (algoritmoActual == ROUND_ROBIN) ? FCFS : algoritmoActual;
            cpuActual = despacharProceso(colaListos, algoDespacho);
            ticksCreaQuantum = 0; 
            if (logMsj == "CPU Inactiva. Esperando procesos...") {
                logMsj = "PID " + to_string(cpuActual->pid) + " entro a la CPU.";
            }
        }

        // JSON (Corregido a (int) para evitar comas de más)
        json << "  { \"tick\": " << tickActual << ", ";
        json << "\"cpu\": " << (cpuActual ? cpuActual->pid : 0) << ", ";
        
        json << "\"listos\": [";
        for(int i=0; i<(int)colaListos.size(); i++) { 
            json << colaListos[i]->pid << (i < (int)colaListos.size()-1 ? ", " : ""); 
        }
        json << "], ";
        
        json << "\"bloqueados\": [";
        for(int i=0; i<(int)colaBloqueados.size(); i++) { 
            json << colaBloqueados[i]->pid << (i < (int)colaBloqueados.size()-1 ? ", " : ""); 
        }
        json << "], ";

        json << "\"terminados\": [";
        for(int i=0; i<(int)colaTerminados.size(); i++) { 
            json << colaTerminados[i]->pid << (i < (int)colaTerminados.size()-1 ? ", " : ""); 
        }
        json << "], ";
        json << "\"log\": \"" << logMsj << "\" }";
        
        if (tickActual < maxTicks) json << ",\n";
        else json << "\n";
        
        tickActual++;
    }
    
    json << "]";
    
    for (auto p : colaNuevos) delete p;
    for (auto p : colaListos) delete p;
    for (auto p : colaBloqueados) delete p;
    for (auto p : colaTerminados) delete p;
    if (cpuActual) delete cpuActual;

    return json.str();
}


int main() {
    srand(time(0)); 

    vector<Proceso> procesosBase;
    for(int i = 1; i <= 5; i++) {
        procesosBase.push_back(generarProcesoAleatorio(i));
    }
    
    ofstream archivo("historial_simulacion.json");
    archivo << "{\n";
    archivo << "\"FCFS\": " << ejecutarSimulacion(FCFS, procesosBase) << ",\n";
    archivo << "\"SJF\": " << ejecutarSimulacion(SJF, procesosBase) << ",\n";
    archivo << "\"ROUND_ROBIN\": " << ejecutarSimulacion(ROUND_ROBIN, procesosBase) << ",\n";
    archivo << "\"ALEATORIO\": " << ejecutarSimulacion(ALEATORIO, procesosBase) << ",\n";
    archivo << "\"PRIORIDAD\": " << ejecutarSimulacion(PRIORIDAD, procesosBase) << ",\n";
    archivo << "\"SRTF\": " << ejecutarSimulacion(SRTF, procesosBase) << ",\n";
    archivo << "\"PRIORIDAD_EXPULSIVA\": " << ejecutarSimulacion(PRIORIDAD_EXPULSIVA, procesosBase) << "\n";
    archivo << "}\n";
    archivo.close();

    cout << "JSON generado correctamente con todos los algoritmos.\n";

    return 0;
}