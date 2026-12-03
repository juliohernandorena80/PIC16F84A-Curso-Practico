# Práctica 3.2: Interrupción por Cambio de Estado (RB4–RB7)

## Objetivo
Detectar pulsaciones en 4 entradas (`RB4` a `RB7`) utilizando una única interrupción (`#INT_RB`) y activando las resistencias **pull-up internas** del Puerto B para ahorrar componentes externos.

## Conexiones en Protoboard
* **RB4–RB7 (Pines 10–13):** 4 pulsadores conectados directamente entre cada pin y `GND` (sin resistencias externas gracias a `port_b_pullups(TRUE)`).
* **RB0–RB3 (Pines 6–9):** 4 LEDs con resistencias de `330 Ω` a `GND`.
