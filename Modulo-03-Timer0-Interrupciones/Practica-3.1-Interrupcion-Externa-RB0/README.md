# Práctica 3.1: Interrupción Externa por RB0/INT

## Objetivo
Atender un evento asíncrono de alta prioridad en el pin **RB0/INT (Pin 6)** sin bloquear el flujo principal del programa (`main`), alternando una señal de alarma visual en **RB1 (Pin 7)**.

## Conexiones en Protoboard
* **RB0 (Pin 6):** Pulsador conectado a `+5V` con resistencia pull-down de `10 kΩ` a `GND`.
* **RB1 (Pin 7):** LED rojo con resistencia limitadora de `330 Ω` a `GND`.
