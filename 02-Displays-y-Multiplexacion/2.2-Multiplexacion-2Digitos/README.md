# 2.2 - Multiplexación de dos dígitos

**Objetivo:** mostrar un contador 00-99 usando un bus de segmentos compartido y selección rápida de dígito.

| Señal | Pin PIC | Conexión |
|---|---|---|
| Segmentos a..g, DP | RB0..RB7, pines 6..13 | Bus común; resistencia limitadora individual por segmento |
| Selección unidades/decenas | RA0/RA1, pines 17/18 | Base de un NPN por display mediante resistencia; emisor a GND, colector al cátodo común |
| Alimentación | VDD pin 14 / VSS pin 5 | +5 V regulados / GND |

**Componentes:** dos displays de cátodo común, dos BC547, ocho resistencias para segmentos y dos resistencias de base.

**Prueba:** observar 00 a 99. Ambos dígitos se refrescan alternadamente; un dígito apagado o imágenes fantasma suele indicar polaridad de selección incorrecta o falta de apagado entre cambios. Limitá la corriente total de segmentos y no excedas la capacidad de los transistores.
