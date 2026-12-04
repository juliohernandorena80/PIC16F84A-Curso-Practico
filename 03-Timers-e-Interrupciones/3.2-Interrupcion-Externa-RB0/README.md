# 3.2 - Interrupción externa por RB0

**Objetivo:** contar flancos descendentes en RB0/INT sin sondeo continuo del pin.

| Señal | Pin PIC | Conexión |
|---|---|---|
| Pulsador/sensor | RB0/INT, pin 6 | Pull-up externa de 10 kΩ a +5 V; contacto/salida de colector abierto a GND |
| Conteo binario | RB1..RB7, pines 7..13 | LEDs con resistencias individuales de 330 Ω |

**Componentes:** pulsador o sensor de salida compatible con 5 V, pull-up, siete LEDs opcionales, resistencias y circuito mínimo.

**Prueba:** cada pulsación descendente incrementa el número binario en LEDs. El contador satura en 127. Un pulsador mecánico puede producir varios flancos; para conteo fiable agregá antirrebote hardware/software o usá un sensor acondicionado.
