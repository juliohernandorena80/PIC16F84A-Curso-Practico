#include <16F84A.h>
#fuses XT, NOWDT, PUT, NOPROTECT
#use delay(clock=4000000)

// Bits RB0..RB6 representan a..g; RB7 es el punto decimal apagado.
// Tabla para display de cátodo común (segmento encendido = nivel alto).
const int8 DIGITO[10] = {
   0x3F, 0x06, 0x5B, 0x4F, 0x66,
   0x6D, 0x7D, 0x07, 0x7F, 0x6F
};

void main(void) {
   int8 numero;
   set_tris_b(0x00);
   output_b(0x00);

   while(TRUE) {
      for(numero = 0; numero < 10; numero++) {
         output_b(DIGITO[numero]);
         delay_ms(1000);
      }
   }
}
