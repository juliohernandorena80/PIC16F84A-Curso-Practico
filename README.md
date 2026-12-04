![Logo HardCBA](00-Recursos-y-Hardware/logo_hardcba.jpg)
# Curso Práctico de Microcontroladores PIC16F84A - HardCBA

Formación práctica en español para aprender a programar, cablear y depurar el PIC16F84A desde las primeras salidas digitales hasta un proyecto integrador. Cada módulo incluye código CCS C, conexiones y una guía de prueba.

## Requisitos

- PIC16F84A-04/P, programador PICkit 2/3 compatible y fuente regulada de **5 V**.
- CCS C Compiler compatible (licencia comercial o versión de evaluación) para compilar las fuentes tal cual. MPLAB X y XC8 se pueden obtener sin costo, pero las fuentes CCS requieren adaptación de sintaxis y drivers.
- Proteus Demonstration (con las limitaciones de la edición gratuita) o SimulIDE, gratuito, para simulación.
- Protoboard, componentes del kit y cableado adecuado. Consultá primero la [guía de troubleshooting](00-Recursos-y-Hardware/Guia_Troubleshooting.md).

## Índice del curso

| Módulo | Contenidos |
|---|---|
| [01 - Entradas y salidas digitales](01-Entradas-Salidas-Digitales/) | LED y pulsador con antirrebote |
| [02 - Displays y multiplexación](02-Displays-y-Multiplexacion/) | Display de 7 segmentos y contador de dos dígitos |
| [03 - Timers e interrupciones](03-Timers-e-Interrupciones/) | Timer0 y eventos externos en RB0 |
| [04 - Periféricos avanzados](04-Perifericos-Avanzados/) | LCD 16x2 y EEPROM interna |
| [05 - Proyecto final: cronotermostato](05-Proyecto-Final-Cronotermostato/) | Integración y discusión de recursos del PIC |

Cada práctica contiene `Codigo/`, `Simulacion/` y `Esquematico/`. Revisá las instrucciones particulares antes de conectar el circuito.

## Kit físico HardCBA

El kit contempla PIC16F84A-04/P, zócalo DIP-18, cristal de 4 MHz, capacitores, protoboard, fuente MB102, display de 7 segmentos, transistores, resistencias, LEDs, pulsadores, potenciómetro y cables Dupont. El detalle de cantidades y función está en la [BOM del kit](00-Recursos-y-Hardware/BOM_Kit_Fisico.md).

## Uso y seguridad

Compilá el `main.c` de la práctica seleccionada, programá el HEX y verificá alimentación, orientación del PIC y resistencias antes de energizar. No conectes el PIC directamente a señales de 12 V ni a una interfaz RS-232 con niveles positivos/negativos; usá un adaptador apropiado.

## Contacto

**HardCBA** · Estocolmo 3350, Córdoba, Argentina

WhatsApp: [0351 533-5996](https://wa.me/5493515335996)

El código de ejemplo se publica bajo la licencia indicada en [LICENSE](LICENSE). Las marcas y herramientas de terceros pertenecen a sus respectivos titulares.