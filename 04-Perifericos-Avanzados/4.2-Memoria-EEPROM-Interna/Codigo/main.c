#include <16F84A.h>
#fuses XT, NOWDT, PUT, NOPROTECT
#use delay(clock=4000000)

#define MARCA_EEPROM 0xA5
#define DIR_MARCA    0
#define DIR_ESTADO   1
#define BOTON        PIN_A0
#define LED          PIN_B0

// El PIC16F84A posee 64 bytes de EEPROM de datos. Se guarda una marca
// para diferenciar una primera ejecución de un estado previamente persistido.
void main(void) {
   int8 estado;
   set_tris_a(0x01);
   set_tris_b(0x00);

   if(read_eeprom(DIR_MARCA) == MARCA_EEPROM) {
      estado = read_eeprom(DIR_ESTADO) ? 1 : 0;
   } else {
      estado = 0;
      write_eeprom(DIR_ESTADO, estado);
      write_eeprom(DIR_MARCA, MARCA_EEPROM);
   }
   output_bit(LED, estado);

   while(TRUE) {
      if(!input(BOTON)) {
         delay_ms(25);
         if(!input(BOTON)) {
            estado = !estado;
            output_bit(LED, estado);
            write_eeprom(DIR_ESTADO, estado);
            while(!input(BOTON)) {
               delay_ms(5);
            }
         }
      }
   }
}
