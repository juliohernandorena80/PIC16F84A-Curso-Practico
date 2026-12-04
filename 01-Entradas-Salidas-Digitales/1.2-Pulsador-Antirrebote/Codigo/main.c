#include <16F84A.h>
#fuses XT, NOWDT, PUT, NOPROTECT
#use delay(clock=4000000)

#define BOTON PIN_A0
#define LED   PIN_B0

// El pulsador conecta RA0 a GND. La resistencia externa mantiene RA0 en alto
// cuando el botón está liberado; la salida RB0 indica el estado presionado.
void main(void) {
   set_tris_a(0x01);       // RA0 entrada; restantes pines de PORTA salidas.
   set_tris_b(0x00);
   output_low(LED);

   while(TRUE) {
      if(!input(BOTON)) {
         delay_ms(25);     // Filtra rebotes mecánicos breves.
         if(!input(BOTON)) {
            output_high(LED);
         }
      } else {
         output_low(LED);
      }
   }
}
