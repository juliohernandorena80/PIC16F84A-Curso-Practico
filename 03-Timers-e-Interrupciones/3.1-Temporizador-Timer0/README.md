# 3.1 - Base de tiempo con Timer0

**Objetivo:** generar una señal de un segundo acumulando 1000 períodos de Timer0 de 1 ms y compensando la fase de recarga.

| Señal | Pin PIC | Uso |
|---|---|---|
| LED de prueba | RB0, pin 6 | Con resistencia de 330 Ω a GND |
| Timer0 | Interno | Reloj Fosc/4 y prescaler 1:4 |
| Oscilador | OSC1 pin 16 / OSC2 pin 15 | Cristal de 4 MHz y dos capacitores de 22 pF |

**Componentes:** circuito mínimo del PIC y LED con resistencia.

**Prueba:** compilá para 4 MHz y medí el período de RB0: se invierte una vez por segundo (un período completo del LED es aproximadamente 2 s). La compensación reduce el error de fase de la recarga; la latencia residual del compilador y la tolerancia del cristal afectan la exactitud absoluta. Para exigir exactitud metrológica, calibrá contra una referencia.
