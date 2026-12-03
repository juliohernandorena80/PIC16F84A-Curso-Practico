# Práctica 4.2: Comunicación Serial RS-232 por Software

## Objetivo
Establecer comunicación bidireccional a **9600 bps** entre el `PIC16F84A` y una PC (mediante conversor USB-TTL CP2102/CH340 o Virtual Terminal en Proteus) utilizando la directiva `#use rs232`.

## Conexiones
* **RA0 (Pin 17 - TX PIC):** Conectar al pin `RX` del conversor USB-TTL / Virtual Terminal.
* **RA1 (Pin 18 - RX PIC):** Conectar al pin `TX` del conversor USB-TTL / Virtual Terminal.
* **RB0 (Pin 6):** LED testigo controlado por comandos seriales.
