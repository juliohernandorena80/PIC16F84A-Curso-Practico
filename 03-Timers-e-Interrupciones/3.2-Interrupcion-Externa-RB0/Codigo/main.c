#include <16F84A.h>
#fuses XT, NOWDT, PUT, NOPROTECT
#use delay(clock=4000000)

volatile int8 eventos = 0;

// RB0/INT está normalmente alto con pull-up externa. El flanco descendente
// incrementa el contador; la ISR no realiza retardos.
#INT_EXT
void isr_evento_rb0(void) {
   if(eventos < 127) {
      eventos++;
   }
}

void main(void) {
   set_tris_b(0x01);       // RB0 entrada; RB1..RB7 salidas.
   output_b(0x00);
   ext_int_edge(H_TO_L);
   clear_interrupt(INT_EXT);
   enable_interrupts(INT_EXT);
   enable_interrupts(GLOBAL);

   while(TRUE) {
      // Indicadores binarios en RB1..RB7; RB0 queda reservado a la entrada.
      output_b((eventos & 0x7F) << 1);
   }
}
