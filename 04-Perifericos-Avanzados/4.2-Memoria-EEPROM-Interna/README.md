# 4.2 - EEPROM interna

**Objetivo:** conservar el estado de una salida aunque se corte la alimentación, usando la EEPROM de datos de 64 bytes.

| Señal | Pin PIC | Conexión |
|---|---|---|
| Pulsador | RA0, pin 17 | Pull-up de 10 kΩ a +5 V; pulsador a GND |
| LED | RB0, pin 6 | Resistencia de 330 Ω en serie |
| EEPROM | Interna | Dirección 0: marca de inicialización; dirección 1: estado |

**Componentes:** pulsador, pull-up, LED y resistencia limitadora.

**Prueba:** alterná el estado con el botón, apagá la alimentación y volvé a encender; el LED debe recuperar el estado anterior. La EEPROM tiene ciclos de escritura limitados: este ejemplo escribe solo al detectar una acción, no continuamente dentro del bucle.
