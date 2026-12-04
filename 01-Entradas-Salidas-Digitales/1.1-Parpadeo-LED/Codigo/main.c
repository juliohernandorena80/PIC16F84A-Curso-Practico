#include <16F84A.h>
#fuses XT, NOWDT, PUT, NOPROTECT
#use delay(clock=4000000)

// Parpadeo básico: un LED conectado a RB0 cambia de estado cada 500 ms.
void main(void) {
   set_tris_b(0x00);       // PORTB completo como salida.
   output_low(PIN_B0);     // Estado inicial conocido.

   while(TRUE) {
      output_toggle(PIN_B0);
      delay_ms(500);
   }
}
