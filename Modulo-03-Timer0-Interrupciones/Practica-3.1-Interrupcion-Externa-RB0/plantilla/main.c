#include <16F84A.h>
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
