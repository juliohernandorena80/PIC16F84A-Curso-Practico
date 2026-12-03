#include <16F84A.h>
#fuses XT, NOWDT, NOPROTECT, PUT
#use delay(clock=4000000)

// El PIC16F84A no tiene UART por hardware; CCS C la implementa por software:
#use rs232(baud=9600, parity=N, xmit=PIN_A0, rcv=PIN_A1, bits=8)

void main() {
   char comando;

   set_tris_b(0x00);
   output_low(PIN_B0);

   printf("\r\nSistema PIC16F84A Listo. Envie '1' (ON) o '0' (OFF):\r\n");

   while(TRUE) {
      // TODO: Verificar si llegó un dato por serie con kbhit()
      // Leer el carácter con getc() y encender/apagar PIN_B0 según corresponda
      
   }
}
