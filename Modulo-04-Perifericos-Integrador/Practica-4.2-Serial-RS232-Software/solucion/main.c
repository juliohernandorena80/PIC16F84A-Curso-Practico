#include <16F84A.h>
#fuses XT, NOWDT, NOPROTECT, PUT
#use delay(clock=4000000)

#use rs232(baud=9600, parity=N, xmit=PIN_A0, rcv=PIN_A1, bits=8)

void main() {
   char comando;

   set_tris_b(0x00);
   output_low(PIN_B0);

   printf("\r\n[HardCBA] PIC16F84A UART Software 9600 bps\r\n");
   printf("Comandos: [1] Encender LED | [0] Apagar LED\r\n");

   while(TRUE) {
      if(kbhit()) {
         comando = getc();
         if(comando == '1') {
            output_high(PIN_B0);
            printf("OK -> LED ENCENDIDO\r\n");
         } else if(comando == '0') {
            output_low(PIN_B0);
            printf("OK -> LED APAGADO\r\n");
         } else {
            printf("Comando no reconocido: %c\r\n", comando);
         }
      }
   }
}
