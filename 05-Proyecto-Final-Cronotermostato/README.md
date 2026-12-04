# Proyecto final - Cronotermostato experimental PIC16F84A

## Alcance y límites técnicos

Este ejercicio integra visualización, botones, salida de control, EEPROM y una aproximación de sensor resistivo. El PIC16F84A tiene 13 líneas de E/S, **no tiene ADC ni UART de hardware**, y RA4 es una salida open-drain. Por eso esta implementación comparte señales y depende de la temporización de software. No es un termostato certificado ni debe controlar directamente una caldera, red eléctrica o equipo de seguridad.

La lectura RC por umbral digital no reemplaza un ADC: requiere calibrar cada conjunto NTC/capacitor y verificarlo con instrumentos. RA4 se usa por turnos para medir y transmitir a 9600 bps. El NTC y el capacitor cargan la línea UART; se eligió un capacitor pequeño de 1 nF y el firmware transmite únicamente después de medir. **Validá la forma de onda y los márgenes de nivel en el circuito real**; si la UART no cumple, la solución correcta es separar eléctricamente el sensor y TX con un multiplexor/etapa externa o agregar un microcontrolador con ADC y UART independientes.

El PWM de RA3 se genera por software durante el barrido. Su frecuencia y ciclo dependen del compilador y del reloj; verificá RA3 con osciloscopio antes de conectar una etapa de potencia. Los botones UP/DOWN comparten RB1/RB2 con dos líneas de segmentos y se leen en una breve ventana de alta impedancia. El SET en RB0 guarda la consigna en EEPROM. La EEPROM guarda muestras de temperatura entera en un anillo de direcciones 1-55; cuatro pares de metadatos en 56-63 conservan el puntero con rotación.

La compilación CCS verificada para este PIC16F84A utiliza **1000 palabras de ROM (98%)**, 28 bytes de RAM en `main()` y tres niveles de pila. Queda muy poco espacio de programa: medí el uso de ROM cada vez que agregues funciones o cambies de versión del compilador. El display no tiene punto decimal dedicado; por ejemplo, `234` representa 23,4 °C.

## Pines y conexiones

| PIC | Función | Conexión recomendada |
|---|---|---|
| RA0 (pin 17) | Selección display 1 | Base de NPN mediante resistor; transistor conmuta cátodo común |
| RA1 (pin 18) | Selección display 2 | Igual que RA0 |
| RA2 (pin 1) | Selección display 3 | Igual que RA0 |
| RA3 (pin 2) | PWM de calefacción | Entrada de etapa externa; nunca alimentar una carga directamente |
| RA4/T0CKI (pin 3) | Sensor RC y TX UART | Nodo NTC 10 kΩ a +5 V, capacitor 1 nF a GND; pull-up y acondicionamiento según medición |
| MCLR/VPP (pin 4) | Reset / programación | Pull-up 10 kΩ a +5 V |
| VSS (pin 5) | Masa | GND común |
| RB0/INT (pin 6) | Botón SET | Pull-up 10 kΩ a +5 V; botón a GND |
| RB1 (pin 7) | Segmento a / botón UP | Bus de segmento y botón compartidos; aislamiento serie de 10 kΩ |
| RB2 (pin 8) | Segmento b / botón DOWN | Bus de segmento y botón compartidos; aislamiento serie de 10 kΩ |
| RB3 (pin 9) | Segmento c | Resistencia limitadora individual |
| RB4 (pin 10) | Segmento d | Resistencia limitadora individual |
| RB5 (pin 11) | Segmento e | Resistencia limitadora individual |
| RB6/PGC (pin 12) | Segmento f / ICSP | Aislar el circuito de carga durante programación |
| RB7/PGD (pin 13) | Segmento g / ICSP | Aislar el circuito de carga durante programación |
| VDD (pin 14) | Alimentación | +5 V regulados y 100 nF a VSS |
| OSC2 (pin 15) | Cristal | Cristal de 20 MHz hacia OSC1 y capacitor de 22 pF a GND |
| OSC1 (pin 16) | Cristal | Cristal de 20 MHz hacia OSC2 y capacitor de 22 pF a GND |

Cada uno de los siete segmentos tiene su propia resistencia limitadora. Los tres cátodos comunes se conmutan con transistores NPN, emisores a GND y colectores al display; dimensioná resistor de base y transistor para la corriente simultánea de segmentos. Para botones compartidos RB1/RB2, agregá pull-up de 10 kΩ en el lado del pin y un resistor serie de 10 kΩ entre cada línea y el pulsador a GND; el firmware pone esos pines como entrada al leer botones.

## Esquemático ASCII de referencia

```text
                  PIC16F84A-20 MHz (DIP-18)
             +--------------------------------+
 +5 V --10k--|4 MCLR                    VDD 14|-- +5 V
             |                                |    | 100 nF
   NTC 10k --+-- RA4/TX 3              VSS  5|-- GND
             |    |                           |
            1 nF  +-- TX serial 9600 (turnado) |
             |                                |
            GND   RA3/PWM 2 -- etapa externa  |
                  RA0 17 -- Rb -- Q1 -- dígito 1
                  RA1 18 -- Rb -- Q2 -- dígito 2
                  RA2  1 -- Rb -- Q3 -- dígito 3
                  RB0  6 -- SET a GND (pull-up 10k)
                  RB1  7 -- segmento a + UP (10k serie)
                  RB2  8 -- segmento b + DOWN (10k serie)
                  RB3  9 -- segmento c
                  RB4 10 -- segmento d
                  RB5 11 -- segmento e
                  RB6 12 -- segmento f / ICSP PGC
                  RB7 13 -- segmento g / ICSP PGD
                  OSC1 16 --+-- cristal 20 MHz --+-- OSC2 15
                            |                    |
                           22 pF                22 pF
                            |                    |
                           GND                  GND
             +--------------------------------+

 RB1..RB7 -- resistencias individuales -- segmentos a..g
 Cátodos comunes de los 3 displays -- colectores Q1/Q2/Q3
 Emisores Q1/Q2/Q3 -- GND
 UP/DOWN: pull-up 10k en RB1/RB2; cada pulsador va a GND
          por resistor serie 10k. Solo se leen con displays apagados.
```

El diagrama es funcional, no sustituye el pinout del display/transistor ni el diseño de la etapa de calefacción. Para programar, el ICSP conecta VPP a MCLR, PGC a RB6, PGD a RB7, VDD y VSS; desconectá o aislá las cargas de los segmentos durante programación.

## Operación y prueba

1. Compilá `Codigo/main.c` en CCS C para PIC16F84A, reloj HS de 20 MHz.
2. Empezá en simulación con la etapa de calefacción desconectada. Comprobá el barrido de tres dígitos, los botones y la interrupción SET.
3. Ajustá empíricamente los umbrales de `medir_temperatura()` con el NTC, capacitor y temperatura de referencia del montaje. Los valores del código son una demostración, no una calibración universal.
4. Verificá en osciloscopio el TX de RA4 (9600 bps nominal), la temporización PWM de RA3 y niveles de RB1/RB2 durante la ventana de lectura.
5. Confirmá que la consigna persiste tras un reinicio y que las muestras recorren el anillo EEPROM. Evitá pruebas de escritura en bucle: la memoria tiene endurance limitada.
6. Usá solo una carga de prueba de baja tensión con etapa de manejo protegida. Para calefacción real hacen falta aislamiento, protecciones, control independiente y evaluación normativa.

## Cambios necesarios para un producto real

Separá medición y comunicaciones con un microcontrolador que integre ADC/UART, o agregá acondicionamiento analógico y multiplexación de señal diseñados para esa función. Incorporá histéresis validada, sensor calibrado, watchdog según análisis de riesgo, límites térmicos independientes y aislamiento galvánico de la carga.
