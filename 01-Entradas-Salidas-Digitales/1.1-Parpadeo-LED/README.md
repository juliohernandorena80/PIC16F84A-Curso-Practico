# 1.1 - Parpadeo de LED

**Objetivo:** configurar una salida digital y hacer parpadear un LED cada 500 ms.

| Señal | Pin PIC | Conexión |
|---|---|---|
| LED | RB0, pin 6 | RB0 → resistencia de 330 Ω → ánodo LED; cátodo a GND |
| Alimentación | VDD pin 14 / VSS pin 5 | +5 V regulados / GND |
| Reloj | OSC1 pin 16 / OSC2 pin 15 | Cristal de 4 MHz y dos capacitores de 22 pF |

**Componentes:** PIC16F84A, LED, resistencia 330 Ω, cristal 4 MHz, dos capacitores 22 pF y desacople 100 nF.

**Prueba:** compilá `Codigo/main.c` en CCS para PIC16F84A a 4 MHz; observá RB0 en Proteus/SimulIDE o programá el HEX y medí un período aproximado de 1 s (500 ms encendido y 500 ms apagado).
