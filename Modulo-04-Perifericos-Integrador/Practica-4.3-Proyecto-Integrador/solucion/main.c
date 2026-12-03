#include <16F84A.h>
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
