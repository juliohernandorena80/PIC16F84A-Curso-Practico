# Práctica 4.3: Proyecto Integrador — Contador Industrial de Lotes

## Objetivo
Integrar **interrupciones por hardware (`RB0/INT`)**, **tablas en ROM para display 7 segmentos**, **entradas con antirrebote (`RA3`)** y **control de potencia/actuador (`RA2`)** en una aplicación real de conteo de piezas por lote.

## Funcionamiento
1. Cada pulso del sensor óptico/inductivo en **RB0** incrementa el contador mediante interrupción inmediata.
2. El display conectado en **RB1–RB7** muestra en tiempo real la cantidad de unidades del lote (`0` a `9`).
3. Al llegar a `9`, se activa la salida **RA2** (relé/baliza de lote completo) y se bloquea el conteo hasta presionar **Reset (`RA3`)**.
