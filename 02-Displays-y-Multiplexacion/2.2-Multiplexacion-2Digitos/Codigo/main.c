#include <16F84A.h>
#fuses XT, NOWDT, PUT, NOPROTECT
#use delay(clock=4000000)

const int8 DIGITO[10] = {
   0x3F, 0x06, 0x5B, 0x4F, 0x66,
   0x6D, 0x7D, 0x07, 0x7F, 0x6F
};

#define UNIDADES PIN_A0
#define DECENAS  PIN_A1

// PORTB lleva los segmentos; transistores NPN conmutan por separado
// el cátodo común de cada display.
void mostrar_digito(int8 patron, int1 es_decena) {
   output_low(UNIDADES);
   output_low(DECENAS);
   output_b(patron);
   if(es_decena) {
      output_high(DECENAS);
   } else {
      output_high(UNIDADES);
   }
   delay_ms(5);
   output_low(UNIDADES);
   output_low(DECENAS);
}

void main(void) {
   int8 cuenta = 0;
   int8 refresco;

   set_tris_a(0x00);
   set_tris_b(0x00);
   output_a(0x00);
   output_b(0x00);

   while(TRUE) {
      for(refresco = 0; refresco < 100; refresco++) {
         mostrar_digito(DIGITO[cuenta % 10], FALSE);
         mostrar_digito(DIGITO[cuenta / 10], TRUE);
      }
      cuenta++;
      if(cuenta >= 100) {
         cuenta = 0;
      }
   }
}
