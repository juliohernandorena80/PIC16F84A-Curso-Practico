# BOM - Kit físico HardCBA PIC16F84A

Cantidades sugeridas para una estación individual. Verificá los valores reales del lote recibido y la tensión nominal de cada componente antes de alimentar.

| Cantidad | Componente / valor | Función |
|---:|---|---|
| 1 | Microcontrolador PIC16F84A-04/P, DIP-18 | CPU del curso; variante apta para cristal de 4 MHz |
| 1 | Zócalo DIP-18 | Permite colocar y retirar el PIC sin forzar sus patas |
| 1 | Cristal de cuarzo de 4 MHz | Reloj externo conectado a OSC1 y OSC2 |
| 2 | Capacitor cerámico de 22 pF | Capacitores de carga para el cristal, según el circuito recomendado |
| 1 | Capacitor cerámico de 100 nF | Desacople entre VDD y VSS, cerca del microcontrolador |
| 1 | Protoboard de 830 puntos | Montaje sin soldadura |
| 1 | Fuente MB102 para protoboard, 3.3 V / 5 V | Alimentación regulada seleccionable; usar salida de 5 V para PIC y revisar configuración |
| 1 | Display de 7 segmentos, cátodo común | Visualización de dígitos y contador |
| 3 | Transistor NPN BC547 | Conmutación de dígitos u otras cargas de baja corriente; verificar pinout |
| 10 | Resistencia de 330 Ω | Limitación de corriente de LEDs y segmentos |
| 5 | Resistencia de 10 kΩ | Pull-up de MCLR, entradas y otros circuitos de prueba |
| 5 | Resistencia de 4.7 kΩ | Pull-up de RA4 y usos adicionales |
| 5 | Resistencia de 1 kΩ | Polarización de base y aislamiento de señales |
| 5 | LED de 5 mm (varios colores) | Indicadores de salida y estado |
| 4 | Pulsador normalmente abierto | Entradas digitales y control de prácticas |
| 1 | Potenciómetro de 10 kΩ | Contraste del LCD o ajuste analógico de prueba |
| 1 juego | Cables Dupont macho-macho | Interconexión sobre protoboard |

## Material adicional para programar

Se requiere un programador ICSP compatible (por ejemplo, PICkit 2/3 genuino o compatible) y una PC con CCS C Compiler o MPLAB X/XC8. No se presupone que el programador esté incluido en el kit.

## Notas de seguridad y compatibilidad

- MB102 puede entregar 3.3 V o 5 V en cada riel según la posición de sus jumpers. Confirmá 5 V con multímetro antes de insertar el PIC.
- Cada segmento del display requiere su propia resistencia limitadora. El transistor debe manejar la corriente total de segmentos dentro de sus límites.
- El BC547 tiene variaciones de pinout según fabricante; consultá su hoja de datos.
- El PIC16F84A no incluye convertidor ADC ni UART de hardware. Las prácticas implementan recursos por software y sus límites deben respetarse.
