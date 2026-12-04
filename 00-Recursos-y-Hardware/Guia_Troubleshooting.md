# Guía de troubleshooting y conexiones

Desenergizá la placa antes de modificar el cableado. El PIC16F84A trabaja con lógica de 5 V; no conectes directamente entradas a 12 V ni a niveles RS-232.

## Alimentación, encapsulado y reset

- En DIP-18, ubicá la muesca o el punto del pin 1. `VDD` es el pin 14 (+5 V) y `VSS` el pin 5 (GND).
- `MCLR/VPP` es el pin 4. Para funcionamiento normal, conectalo a +5 V mediante una resistencia de **10 kΩ**. El programador debe poder llevarlo a VPP durante programación; evitá cargar esta línea con capacitores grandes.
- Colocá un capacitor cerámico de **100 nF** entre los pines 14 y 5, lo más cerca posible del PIC.

```text
+5 V ----+---------------- pin 14 VDD
         |
        10 kΩ
         |
         +---------------- pin 4 MCLR/VPP
GND ---------------------- pin 5 VSS
       [100 nF entre VDD y VSS]
```

## Cristal de 4 MHz

Configurá `#fuses XT, NOWDT, PUT, NOPROTECT` y `#use delay(clock=4000000)` en CCS C. Conectá el cristal entre `OSC1/CLKIN` (pin 16) y `OSC2/CLKOUT` (pin 15); instalá un capacitor cerámico de **22 pF desde cada terminal del cristal a GND**. Mantené cortas estas conexiones. La configuración HS corresponde a frecuencias más altas; no la uses para el cristal de 4 MHz.

## RA4 es open-drain

`RA4/T0CKI` (pin 3) no entrega un nivel alto como una salida CMOS común: su salida puede llevar la línea a nivel bajo o dejarla en alta impedancia. Para obtener un nivel alto, agregá una resistencia **pull-up externa** (por ejemplo 4.7 kΩ a 10 kΩ hacia +5 V). Considerá esta característica al conectar LEDs, sensores, UART o una carga.

```text
+5 V
 |
4.7 kΩ a 10 kΩ
 |
+---------------- RA4/T0CKI (pin 3)
```

No uses RA4 para excitar directamente cargas que necesiten corriente de salida en nivel alto. Un LED puede conectarse desde +5 V a RA4 (con resistencia limitadora) para que el PIC lo hunda a GND.

## Programación ICSP

Las señales ICSP del PIC16F84A son `MCLR/VPP`, `RB6/PGC` y `RB7/PGD`, además de alimentación y masa. Verificá el pinout del programador particular antes de conectar; la numeración de su conector puede cambiar entre modelos.

```text
PICkit 2/3                     PIC16F84A DIP-18
1 VPP/MCLR  -----------------> pin 4 MCLR/VPP
2 VDD target ----------------> pin 14 VDD (+5 V)
3 VSS -----------------------> pin 5 VSS (GND)
4 ICSPDAT/PGD ---------------> pin 13 RB7/PGD
5 ICSPCLK/PGC ---------------> pin 12 RB6/PGC
6 PGM (si el programador lo expone) -> dejar sin conectar*

*El PIC16F84A no usa LVP/PGM. No conectes esta señal a un pin del PIC.
```

Durante ICSP, evitá que el circuito externo fuerce RB6/RB7 o MCLR. Si el programador alimenta el objetivo, no conectes al mismo tiempo otra fuente de 5 V salvo que el diseño admita explícitamente ambas.

## Síntomas comunes

| Síntoma | Revisiones iniciales |
|---|---|
| No programa | Orientación del PIC, VDD/VSS, MCLR, selección de dispositivo, cableado PGC/PGD y conflictos de carga |
| El PIC se reinicia | Fuente regulada, capacitor de 100 nF, conexión de masa y caída de tensión al activar cargas |
| El tiempo no coincide | Frecuencia del cristal y correspondencia entre cristal, fusible y `#use delay` |
| RA4 no sube a nivel alto | Pull-up externa, cableado y carga conectada |
| Display ilegible | Tipo de ánodo/cátodo común, orden de segmentos, resistencias individuales y multiplexación |
| UART con caracteres erróneos | Niveles lógicos compatibles, masa común, polaridad, velocidad y reloj configurado |

Para motores, relés y cargas inductivas usá una etapa de manejo apropiada y diodo de rueda libre. Nunca alimentes una bobina directamente desde un pin del PIC.
