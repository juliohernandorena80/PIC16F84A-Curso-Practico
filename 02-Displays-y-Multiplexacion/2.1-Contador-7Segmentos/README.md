# 2.1 - Contador en display de 7 segmentos

**Objetivo:** mostrar los dígitos decimales 0 a 9 en un display de cátodo común.

| Señal | Pin PIC | Segmento |
|---|---|---|
| PORTB | RB0..RB6, pines 6..12 | a..g, cada uno con resistencia individual de 330 Ω |
| Punto decimal | RB7, pin 13 | DP; permanece apagado |
| Cátodo común | GND | Conectar el común del display a GND |

**Componentes:** display de cátodo común, 7 resistencias de 330 Ω, PIC16F84A y circuito mínimo.

**Prueba:** ejecutar el HEX y comprobar el conteo ascendente con un segundo por dígito. Si los segmentos no coinciden, verificá el pinout del display y el orden a-g antes de cambiar la tabla.
