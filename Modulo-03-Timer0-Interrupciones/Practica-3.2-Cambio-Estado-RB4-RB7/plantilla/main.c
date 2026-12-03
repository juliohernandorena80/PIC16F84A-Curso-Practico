#include <16F84A.h>
#fuses XT, NOWDT, NOPROTECT, PUT
#use delay(clock=4000000)

// TODO 1: Implementar la rutina #INT_RB
// Recordar leer el puerto B (input_b()) dentro de la ISR para limpiar el flag RBIF


void main() {
   // RB4-RB7 como entradas (0xF0), RB0-RB3 como salidas para LEDs indicadores
   set_tris_b(0xF0);
   output_b(0x00);

   // TODO 2: Habilitar resistencias pull-up internas del Puerto B con port_b_pullups(TRUE)
   // TODO 3: Habilitar INT_RB y GLOBAL
   

   while(TRUE) {
      // El microcontrolador puede realizar otras tareas o entrar en sleep()
      delay_ms(100);
   }
}
