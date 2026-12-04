# 4.1 - LCD 16x2 en modo de 4 bits

**Objetivo:** inicializar un LCD compatible con HD44780, mostrar un título y actualizar un contador.

| Señal LCD | Pin PIC | Nota |
|---|---|---|
| EN / RS / RW | RB0 / RB1 / RB2 | RW se controla desde RB2; también puede cablearse a GND adaptando el driver |
| D4..D7 | RB4..RB7 | Interfaz de datos de 4 bits |
| VSS / VDD / V0 | GND / +5 V / cursor de potenciómetro 10 kΩ | Contraste en V0 |

**Componentes:** LCD 16x2, potenciómetro de 10 kΩ, resistencias/circuito mínimo y driver `lcd.c` de CCS.

**Prueba:** en CCS, asegurate de que `lcd.c` esté instalado en la ruta de drivers del compilador. En simulación verificá el pinout y ajustá contraste; la primera fila muestra el título y la segunda el tiempo.
