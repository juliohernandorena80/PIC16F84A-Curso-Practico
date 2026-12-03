import os
import zipfile

# ==============================================================================
# 1. DEFINICIÓN DE ARCHIVOS DE CÓDIGO (MÓDULOS 3 Y 4 FALTANTES + BASE)
# ==============================================================================

ARCHIVOS = {
    # --- MÓDULO 3: INTERRUPCIONES ---
    "Modulo-03-Timer0-Interrupciones/Practica-3.1-Interrupcion-Externa-RB0/plantilla/main.c": """#include <16F84A.h>
#fuses XT, NOWDT, NOPROTECT, PUT
#use delay(clock=4000000)

// Variable compartida entre la interrupción y el bucle principal
volatile int1 estado_alarma = 0;

// TODO 1: Declarar la directiva #INT_EXT y la función de atención a la interrupción
// Al detectarse un flanco en RB0/INT, invertir 'estado_alarma'


void main() {
   set_tris_b(0x01); // RB0 como entrada (INT), RB1-RB7 como salidas
   output_b(0x00);

   // TODO 2: Configurar el flanco de disparo (L_TO_H o H_TO_L) con ext_int_edge()
   // TODO 3: Habilitar la interrupción externa (INT_EXT) y las globales (GLOBAL)
   

   while(TRUE) {
      if(estado_alarma) {
         output_toggle(PIN_B1);
         delay_ms(200);
      } else {
         output_low(PIN_B1);
      }
   }
}
""",
    "Modulo-03-Timer0-Interrupciones/Practica-3.1-Interrupcion-Externa-RB0/solucion/main.c": """#include <16F84A.h>
#fuses XT, NOWDT, NOPROTECT, PUT
#use delay(clock=4000000)

volatile int1 estado_alarma = 0;

#INT_EXT
void isr_rb0_externa(void) {
   estado_alarma = !estado_alarma; // Conmuta el estado al pulsar RB0
}

void main() {
   set_tris_b(0x01); // RB0 entrada (INT), RB1 salida LED alarma
   output_b(0x00);

   ext_int_edge(L_TO_H);         // Disparo por flanco ascendente (0V -> 5V)
   enable_interrupts(INT_EXT);   // Habilita interrupción externa en RB0
   enable_interrupts(GLOBAL);    // Habilita interrupciones globales (GIE=1)

   while(TRUE) {
      if(estado_alarma) {
         output_toggle(PIN_B1);  // Destello rápido mientras alarma está activa
         delay_ms(200);
      } else {
         output_low(PIN_B1);
      }
   }
}
""",
    "Modulo-03-Timer0-Interrupciones/Practica-3.1-Interrupcion-Externa-RB0/README.md": """# Práctica 3.1: Interrupción Externa por RB0/INT

## Objetivo
Atender un evento asíncrono de alta prioridad en el pin **RB0/INT (Pin 6)** sin bloquear el flujo principal del programa (`main`), alternando una señal de alarma visual en **RB1 (Pin 7)**.

## Conexiones en Protoboard
* **RB0 (Pin 6):** Pulsador conectado a `+5V` con resistencia pull-down de `10 kΩ` a `GND`.
* **RB1 (Pin 7):** LED rojo con resistencia limitadora de `330 Ω` a `GND`.
""",

    "Modulo-03-Timer0-Interrupciones/Practica-3.2-Cambio-Estado-RB4-RB7/plantilla/main.c": """#include <16F84A.h>
#fuses XT, NOWDT, NOPROTECT, PUT
#use delay(clock=4000000)

// TODO 1: Implementar la rutina #INT_RB
// Recordar leer el puerto B (input_b()) dentro de la ISR para limpiar el flag RBIF


void main() {
   // RB4-RB7 como entradas (0xF0), RB0-RB3 como salidas para LEDs indicadores
   set_tris_b(0xF0);
   output_b(0x00);

   // TODO 2: Habilitar resistencias pull-up internas del Puerto B con port_b_pullups(TRUE)
   // TODO 3: Habilitar INT_RB y GLOBAL
   

   while(TRUE) {
      // El microcontrolador puede realizar otras tareas o entrar en sleep()
      delay_ms(100);
   }
}
""",
    "Modulo-03-Timer0-Interrupciones/Practica-3.2-Cambio-Estado-RB4-RB7/solucion/main.c": """#include <16F84A.h>
#fuses XT, NOWDT, NOPROTECT, PUT
#use delay(clock=4000000)

#INT_RB
void isr_cambio_puerto_b(void) {
   int8 estado_b = input_b(); // Lectura obligatoria para eliminar condición de discrepancia (mismatch)

   // Con pull-ups activos, un pulsador a GND se lee como 0
   if(!bit_test(estado_b, 4)) output_toggle(PIN_B0);
   if(!bit_test(estado_b, 5)) output_toggle(PIN_B1);
   if(!bit_test(estado_b, 6)) output_toggle(PIN_B2);
   if(!bit_test(estado_b, 7)) output_toggle(PIN_B3);
}

void main() {
   set_tris_b(0xF0);         // RB4..RB7 entradas, RB0..RB3 salidas
   output_b(0x00);

   port_b_pullups(TRUE);     // Activa pull-ups internos del PIC16F84A en PORTB
   clear_interrupt(INT_RB);  // Limpia bandera previa antes de habilitar
   enable_interrupts(INT_RB);
   enable_interrupts(GLOBAL);

   while(TRUE) {
      delay_ms(100);
   }
}
""",
    "Modulo-03-Timer0-Interrupciones/Practica-3.2-Cambio-Estado-RB4-RB7/README.md": """# Práctica 3.2: Interrupción por Cambio de Estado (RB4–RB7)

## Objetivo
Detectar pulsaciones en 4 entradas (`RB4` a `RB7`) utilizando una única interrupción (`#INT_RB`) y activando las resistencias **pull-up internas** del Puerto B para ahorrar componentes externos.

## Conexiones en Protoboard
* **RB4–RB7 (Pines 10–13):** 4 pulsadores conectados directamente entre cada pin y `GND` (sin resistencias externas gracias a `port_b_pullups(TRUE)`).
* **RB0–RB3 (Pines 6–9):** 4 LEDs con resistencias de `330 Ω` a `GND`.
""",

    # --- MÓDULO 4: PERIFÉRICOS E INTEGRADOR ---
    "Modulo-04-Perifericos-Integrador/Practica-4.1-LCD-16x2-4Bits/plantilla/main.c": """#include <16F84A.h>
#fuses XT, NOWDT, NOPROTECT, PUT
#use delay(clock=4000000)

// Definición de pines para el driver lcd.c en modo 4 bits sobre PORTB
#define LCD_ENABLE_PIN  PIN_B0
#define LCD_RS_PIN      PIN_B1
#define LCD_RW_PIN      PIN_B2
#define LCD_DATA4       PIN_B4
#define LCD_DATA5       PIN_B5
#define LCD_DATA6       PIN_B6
#define LCD_DATA7       PIN_B7

#include <lcd.c>

void main() {
   int16 segundos = 0;

   // TODO 1: Inicializar el módulo LCD con lcd_init()
   

   // TODO 2: Mostrar en la fila 1 el título "HardCBA PIC16F84"
   

   while(TRUE) {
      // TODO 3: Posicionar el cursor en la fila 2 (lcd_gotoxy(1, 2))
      // e imprimir el contador de tiempo transcurrido usando printf(lcd_putc, ...)
      

      delay_ms(1000);
      segundos++;
   }
}
""",
    "Modulo-04-Perifericos-Integrador/Practica-4.1-LCD-16x2-4Bits/solucion/main.c": """#include <16F84A.h>
#fuses XT, NOWDT, NOPROTECT, PUT
#use delay(clock=4000000)

#define LCD_ENABLE_PIN  PIN_B0
#define LCD_RS_PIN      PIN_B1
#define LCD_RW_PIN      PIN_B2
#define LCD_DATA4       PIN_B4
#define LCD_DATA5       PIN_B5
#define LCD_DATA6       PIN_B6
#define LCD_DATA7       PIN_B7

#include <lcd.c>

void main() {
   int16 segundos = 0;

   lcd_init(); // Inicializa el controlador HD44780 en modo 4 bits

   lcd_gotoxy(1, 1);
   printf(lcd_putc, "HardCBA PIC16F84");

   while(TRUE) {
      lcd_gotoxy(1, 2);
      printf(lcd_putc, "Tiempo: %04Lu s", segundos);

      delay_ms(1000);
      segundos++;
   }
}
""",
    "Modulo-04-Perifericos-Integrador/Practica-4.1-LCD-16x2-4Bits/README.md": """# Práctica 4.1: Pantalla LCD Alfanumérica 16x2 (Modo 4 Bits)

## Objetivo
Controlar un display LCD estándar (controlador HD44780) utilizando solo 7 líneas del **Puerto B** en interfaz de 4 bits.

## Conexiones en Protoboard
* **VDD / VSS:** `+5V` y `GND` (Pin 2 y Pin 1 del LCD).
* **VEE (Contraste - Pin 3 LCD):** Cursor central de un potenciómetro de `10 kΩ` conectado entre `+5V` y `GND`.
* **Control:** `EN -> RB0`, `RS -> RB1`, `RW -> RB2`.
* **Datos:** `D4 -> RB4`, `D5 -> RB5`, `D6 -> RB6`, `D7 -> RB7` (`D0–D3` quedan sin conectar).
""",

    "Modulo-04-Perifericos-Integrador/Practica-4.2-Serial-RS232-Software/plantilla/main.c": """#include <16F84A.h>
#fuses XT, NOWDT, NOPROTECT, PUT
#use delay(clock=4000000)

// El PIC16F84A no tiene UART por hardware; CCS C la implementa por software:
#use rs232(baud=9600, parity=N, xmit=PIN_A0, rcv=PIN_A1, bits=8)

void main() {
   char comando;

   set_tris_b(0x00);
   output_low(PIN_B0);

   printf("\\r\\nSistema PIC16F84A Listo. Envie '1' (ON) o '0' (OFF):\\r\\n");

   while(TRUE) {
      // TODO: Verificar si llegó un dato por serie con kbhit()
      // Leer el carácter con getc() y encender/apagar PIN_B0 según corresponda
      
   }
}
""",
    "Modulo-04-Perifericos-Integrador/Practica-4.2-Serial-RS232-Software/solucion/main.c": """#include <16F84A.h>
#fuses XT, NOWDT, NOPROTECT, PUT
#use delay(clock=4000000)

#use rs232(baud=9600, parity=N, xmit=PIN_A0, rcv=PIN_A1, bits=8)

void main() {
   char comando;

   set_tris_b(0x00);
   output_low(PIN_B0);

   printf("\\r\\n[HardCBA] PIC16F84A UART Software 9600 bps\\r\\n");
   printf("Comandos: [1] Encender LED | [0] Apagar LED\\r\\n");

   while(TRUE) {
      if(kbhit()) {
         comando = getc();
         if(comando == '1') {
            output_high(PIN_B0);
            printf("OK -> LED ENCENDIDO\\r\\n");
         } else if(comando == '0') {
            output_low(PIN_B0);
            printf("OK -> LED APAGADO\\r\\n");
         } else {
            printf("Comando no reconocido: %c\\r\\n", comando);
         }
      }
   }
}
""",
    "Modulo-04-Perifericos-Integrador/Practica-4.2-Serial-RS232-Software/README.md": """# Práctica 4.2: Comunicación Serial RS-232 por Software

## Objetivo
Establecer comunicación bidireccional a **9600 bps** entre el `PIC16F84A` y una PC (mediante conversor USB-TTL CP2102/CH340 o Virtual Terminal en Proteus) utilizando la directiva `#use rs232`.

## Conexiones
* **RA0 (Pin 17 - TX PIC):** Conectar al pin `RX` del conversor USB-TTL / Virtual Terminal.
* **RA1 (Pin 18 - RX PIC):** Conectar al pin `TX` del conversor USB-TTL / Virtual Terminal.
* **RB0 (Pin 6):** LED testigo controlado por comandos seriales.
""",

    "Modulo-04-Perifericos-Integrador/Practica-4.3-Proyecto-Integrador/plantilla/main.c": """#include <16F84A.h>
#fuses XT, NOWDT, NOPROTECT, PUT
#use delay(clock=4000000)

// PROYECTO INTEGRADOR: Contador Industrial de Piezas con Límite Programable
// Integra: Timer0 (base de tiempo), Interrupción externa RB0 (sensor de piezas)
// y Display 7 segmentos / Salida de relé de corte.

#define SENSOR_PIEZA PIN_B0
#define SALIDA_RELE  PIN_A2
#define BOTON_RESET  PIN_A3

volatile int8 piezas_contadas = 0;
const int8 META_LOTE = 10;

// TODO: Completar la interrupción externa en RB0 para contar cada pieza detectada
// y el bucle principal para activar SALIDA_RELE al alcanzar META_LOTE.

void main() {
   set_tris_a(0x08); // RA3 entrada (Reset), RA2 salida (Relé)
   set_tris_b(0x01); // RB0 entrada (Sensor), RB1-RB7 salidas display
   output_low(SALIDA_RELE);

   while(TRUE) {
      // Implementar lógica de visualización, verificación de meta y botón de reset
   }
}
""",
    "Modulo-04-Perifericos-Integrador/Practica-4.3-Proyecto-Integrador/solucion/main.c": """#include <16F84A.h>
#fuses XT, NOWDT, NOPROTECT, PUT
#use delay(clock=4000000)

#define SALIDA_RELE  PIN_A2
#define BOTON_RESET  PIN_A3

const int8 DIGITOS_7SEG[10] = {
   0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F
};

volatile int8 piezas_contadas = 0;
const int8 META_LOTE = 9; // Lote de 9 piezas (0 a 9)

#INT_EXT
void isr_sensor_pieza(void) {
   if(piezas_contadas < META_LOTE) {
      piezas_contadas++;
   }
}

void main() {
   set_tris_a(0x08); // RA3 entrada reset, RA2 salida relé/alarma
   set_tris_b(0x01); // RB0 entrada sensor, RB1..RB7 salidas segmentos (desplazado 1 bit)
   output_low(SALIDA_RELE);

   ext_int_edge(L_TO_H);
   enable_interrupts(INT_EXT);
   enable_interrupts(GLOBAL);

   while(TRUE) {
      // Muestra el conteo actual en RB1..RB7 (desplazamos 1 bit a la izquierda para dejar RB0 libre)
      output_b((DIGITOS_7SEG[piezas_contadas] << 1));

      // Verifica si se completó el lote
      if(piezas_contadas >= META_LOTE) {
         output_high(SALIDA_RELE); // Activa indicador/relé de lote completo
      } else {
         output_low(SALIDA_RELE);
      }

      // Pulsador de reinicio de lote en RA3 (activo en bajo con pull-up externa)
      if(!input(BOTON_RESET)) {
         delay_ms(30); // Antirrebote
         if(!input(BOTON_RESET)) {
            piezas_contadas = 0;
            output_low(SALIDA_RELE);
            while(!input(BOTON_RESET)); // Espera a que suelte el botón
         }
      }
   }
}
""",
    "Modulo-04-Perifericos-Integrador/Practica-4.3-Proyecto-Integrador/README.md": """# Práctica 4.3: Proyecto Integrador — Contador Industrial de Lotes

## Objetivo
Integrar **interrupciones por hardware (`RB0/INT`)**, **tablas en ROM para display 7 segmentos**, **entradas con antirrebote (`RA3`)** y **control de potencia/actuador (`RA2`)** en una aplicación real de conteo de piezas por lote.

## Funcionamiento
1. Cada pulso del sensor óptico/inductivo en **RB0** incrementa el contador mediante interrupción inmediata.
2. El display conectado en **RB1–RB7** muestra en tiempo real la cantidad de unidades del lote (`0` a `9`).
3. Al llegar a `9`, se activa la salida **RA2** (relé/baliza de lote completo) y se bloquea el conteo hasta presionar **Reset (`RA3`)**.
"""
}

def main():
    print("Creando estructura completa de carpetas y archivos del curso PIC16F84A...")
    for ruta_relativa, contenido in ARCHIVOS.items():
        directorio = os.path.dirname(ruta_relativa)
        if directorio:
            os.makedirs(directorio, exist_ok=True)
        with open(ruta_relativa, "w", encoding="utf-8") as f:
            f.write(contenido.strip() + "\n")
        print(f"  [+] Creado: {ruta_relativa}")

    os.makedirs("00-Recursos-y-Hardware", exist_ok=True)
    print("\n[LISTO] Todos los módulos y prácticas faltantes fueron generados en tu carpeta actual.")
    print("Siguiente paso: copiá 'PIC16F84A_Custom_DIP18.fzpz' y 'Hoja_Bienvenida_Kit.html' en '00-Recursos-y-Hardware/' y subilo a GitHub.")

if __name__ == "__main__":
    main()