<script lang="ts">
    import historialData from './historial_simulacion.json'; 

    let algoritmo = $state('FCFS');
    let tickActual = $state(0);
    let reproduciendo = $state(false);
    let intervalo: ReturnType<typeof setInterval>;

    // Aislamos los datos del algoritmo seleccionado actualmente
    let datosAlgoritmo = $derived(historialData[algoritmo]);
    
    // Obtenemos el tick actual de esos datos
    let estadoActual = $derived(
        datosAlgoritmo.find((d: any) => d.tick === tickActual) || datosAlgoritmo[0]
    );

    function toggleReproduccion() {
        reproduciendo = !reproduciendo;
        if (reproduciendo) {
            intervalo = setInterval(() => {
                // Ahora validamos contra la longitud del arreglo específico
                if (tickActual < datosAlgoritmo.length - 1) {
                    tickActual++;
                } else {
                    reproduciendo = false;
                    clearInterval(intervalo);
                }
            }, 600);
        } else {
            clearInterval(intervalo);
        }
    }
    
    function reiniciar() {
        tickActual = 0;
        reproduciendo = false;
        clearInterval(intervalo);
    }
</script>

<div class="contenedor">
    <header>
        <h2>Simulador de Planificación</h2>
        
        <select bind:value={algoritmo} onchange={reiniciar} class="selector">
            <optgroup label="No Expulsivos">
                <option value="FCFS">FCFS</option>
                <option value="SJF">SJF (Trabajo más corto)</option>
                <option value="ALEATORIO">Aleatorio</option>
                <option value="PRIORIDAD">Basado en Prioridad</option>
            </optgroup>
            <optgroup label="Expulsivos">
                <option value="ROUND_ROBIN">Round Robin</option>
                <option value="SRTF">SRTF (Menor tiempo restante)</option>
                <option value="PRIORIDAD_EXPULSIVA">Prioridad Expulsiva</option>
            </optgroup>
        </select>

        
        <div class="controles">
            <button onclick={toggleReproduccion}>
                {reproduciendo ? 'Pausar' : 'Reproducir'}
            </button>
            <button class="btn-secundario" onclick={reiniciar}>Reiniciar</button>
            <span class="reloj">Tick: {tickActual}</span>
        </div>
    </header>

    <div class="tablero">
        <div class="columna">
            <h3>Listos</h3>
            <div class="cola">
                {#if estadoActual.listos.length === 0} <span class="vacio">-</span> {/if}
                {#each estadoActual.listos as pid}
                    <div class="proceso-caja">PID {pid}</div>
                {/each}
            </div>
        </div>
        
        <div class="columna cpu">
            <h3>CPU</h3>
            <div class="cola">
                {#if estadoActual.cpu !== 0}
                    <div class="proceso-caja activo">PID {estadoActual.cpu}</div>
                {:else}
                    <span class="vacio">Inactiva</span>
                {/if}
            </div>
        </div>

        <div class="columna">
            <h3>Bloqueados</h3>
            <div class="cola">
                {#if estadoActual.bloqueados.length === 0} <span class="vacio">-</span> {/if}
                {#each estadoActual.bloqueados as pid}
                    <div class="proceso-caja bloqueado">PID {pid}</div>
                {/each}
            </div>
        </div>

        <div class="columna">
            <h3>Terminados</h3>
            <div class="cola">
                {#if estadoActual.terminados.length === 0} <span class="vacio">-</span> {/if}
                {#each estadoActual.terminados as pid}
                    <div class="proceso-caja terminado">PID {pid}</div>
                {/each}
            </div>
        </div>
    </div>
    <div class="registro">
    <h3>Log del Sistema</h3>
    <div class="log-lista">
        {#each datosAlgoritmo.slice(0, tickActual + 1).reverse() as estado}
            <p><strong>[Tick {estado.tick}]</strong> > {estado.log}</p>
        {/each}
    </div>
</div>
</div>

<style>
    :global(body) { background-color: #fcfcfc; margin: 0; }
    
    .contenedor { 
        font-family: system-ui, -apple-system, sans-serif; 
        max-width: 900px; 
        margin: 2rem auto; 
        padding: 2rem; 
        color: #1a1a1a; 
    }
    
    header { 
        display: flex; 
        justify-content: space-between; 
        align-items: center; 
        margin-bottom: 3rem; 
    }

    h2 { margin: 0; font-weight: 500; }

    .selector {
        padding: 0.5rem;
        border-radius: 6px;
        font-size: 1rem;
        cursor: pointer;
    }
    
    .controles { display: flex; gap: 1rem; align-items: center; }
    
    button { 
        background: #000; 
        color: #fff; 
        border: none; 
        padding: 0.6rem 1.2rem; 
        border-radius: 6px; 
        cursor: pointer; 
        font-weight: 500;
    }
    
    .btn-secundario { background: #e5e5e5; color: #000; }
    
    .reloj { font-variant-numeric: tabular-nums; font-weight: 600; width: 60px; }

    .tablero { 
        display: grid; 
        grid-template-columns: repeat(4, 1fr); /* Ahora son 4 columnas */
        gap: 1.5rem; 
    }
    .cola {
        display: flex;
        flex-direction: column;
        gap: 0.5rem;
        margin-top: 1rem;
        min-height: 150px;
    }
    .proceso-caja {
        background: #f0f0f0;
        border: 1px solid #ddd;
        padding: 0.8rem;
        border-radius: 6px;
        font-weight: bold;
    }
    .activo { background: #000; color: #fff; border-color: #000; }
    .bloqueado { background: #fff3cd; border-color: #ffe69c; color: #664d03; }
    .terminado { background: #d1e7dd; border-color: #a3cfbb; color: #0f5132; }
    .vacio { color: #aaa; font-style: italic; }

    .columna { 
        background: #fff; 
        border: 1px solid #eaeaea; 
        border-radius: 12px; 
        padding: 2rem; 
        text-align: center; 
    }
    
    .columna h3 { margin-top: 0; color: #666; font-size: 0.9rem; text-transform: uppercase; letter-spacing: 1px; }

    .columna.cpu { 
        border-color: #000; 
        box-shadow: 0 10px 30px rgba(0,0,0,0.04); 
        transform: scale(1.05);
    }

    .proceso, .contador { 
        font-size: 2rem; 
        font-weight: 600; 
        margin-top: 1rem; 
    }
    .contador { color: #888; }

    .registro {
    margin-top: 2rem;
    padding: 1rem;
    background: #1e1e1e;
    color: #00ff00;
    border-radius: 6px;
    font-family: monospace;
    }

    .registro h3 { margin-top: 0; color: #fff; font-size: 1rem; }

    .log-lista {
    max-height: 250px;
    overflow-y: auto;
    margin-top: 1rem;
    padding-right: 1rem;
}   

.log-lista p { 
    margin: 0.4rem 0; 
    font-size: 0.95rem; 
    border-bottom: 1px solid #333;
    padding-bottom: 0.4rem;
}
</style>