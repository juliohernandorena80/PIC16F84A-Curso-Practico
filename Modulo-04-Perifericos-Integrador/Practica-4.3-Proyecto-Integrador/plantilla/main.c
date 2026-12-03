#include <16F84A.h>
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
