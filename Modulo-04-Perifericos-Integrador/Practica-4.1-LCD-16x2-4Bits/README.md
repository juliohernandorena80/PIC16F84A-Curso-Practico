# Práctica 4.1: Pantalla LCD Alfanumérica 16x2 (Modo 4 Bits)

## Objetivo
Controlar un display LCD estándar (controlador HD44780) utilizando solo 7 líneas del **Puerto B** en interfaz de 4 bits.

## Conexiones en Protoboard
* **VDD / VSS:** `+5V` y `GND` (Pin 2 y Pin 1 del LCD).
* **VEE (Contraste - Pin 3 LCD):** Cursor central de un potenciómetro de `10 kΩ` conectado entre `+5V` y `GND`.
* **Control:** `EN -> RB0`, `RS -> RB1`, `RW -> RB2`.
* **Datos:** `D4 -> RB4`, `D5 -> RB5`, `D6 -> RB6`, `D7 -> RB7` (`D0–D3` quedan sin conectar).
