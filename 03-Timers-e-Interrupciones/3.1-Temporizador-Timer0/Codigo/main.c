#include <16F84A.h>
#fuses XT, NOWDT, PUT, NOPROTECT
#use delay(clock=4000000)

volatile int16 milisegundos = 0;
volatile int1 segundo_listo = FALSE;

// Fosc/4 = 1 MHz; prescaler 1:4 produce ticks de 4 us.
// La recarga a partir del valor actual compensa la fase transcurrida en la ISR.
#INT_RTCC
void isr_timer0(void) {
   set_rtcc(get_rtcc() + 6);
   milisegundos++;
   if(milisegundos >= 1000) {
      milisegundos = 0;
      segundo_listo = TRUE;
   }
}

void main(void) {
   set_tris_b(0x00);
   output_low(PIN_B0);
   setup_counters(RTCC_INTERNAL, RTCC_DIV_4);
   set_rtcc(6);
   clear_interrupt(INT_RTCC);
   enable_interrupts(INT_RTCC);
   enable_interrupts(GLOBAL);

   while(TRUE) {
      disable_interrupts(GLOBAL);
      if(segundo_listo) {
         segundo_listo = FALSE;
         enable_interrupts(GLOBAL);
         output_toggle(PIN_B0);
      } else {
         enable_interrupts(GLOBAL);
      }
   }
}
