#include <16F84A.h>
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
