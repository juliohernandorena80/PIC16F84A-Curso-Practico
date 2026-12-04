# 1.2 - Pulsador con antirrebote

**Objetivo:** leer un pulsador activo en bajo y filtrar rebotes por software.

| Señal | Pin PIC | Conexión |
|---|---|---|
| Pulsador | RA0, pin 17 | RA0 a +5 V mediante 10 kΩ; botón entre RA0 y GND |
| LED | RB0, pin 6 | RB0 → resistencia 330 Ω → ánodo LED; cátodo a GND |
| Alimentación | VDD pin 14 / VSS pin 5 | +5 V regulados / GND |

**Componentes:** pulsador, resistencia pull-up de 10 kΩ, LED, resistencia 330 Ω y circuito mínimo del PIC.

**Prueba:** al mantener apretado el botón, el LED enciende; al soltarlo, apaga. Simulá pulsaciones y confirmá que los rebotes no generan un estado errático. El retardo de 25 ms es una solución didáctica; no bloquees con este método una aplicación que necesite atender tareas en tiempo real.
