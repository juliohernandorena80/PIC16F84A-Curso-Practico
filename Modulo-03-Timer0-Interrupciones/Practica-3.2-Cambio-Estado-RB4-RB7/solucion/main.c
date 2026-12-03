#include <16F84A.h>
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
