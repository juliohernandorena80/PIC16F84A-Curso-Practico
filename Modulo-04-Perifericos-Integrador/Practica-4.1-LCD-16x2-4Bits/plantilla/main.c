#include <16F84A.h>
#fuses XT, NOWDT, NOPROTECT, PUT
#use delay(clock=4000000)

// Definición de pines para el driver lcd.c en modo 4 bits sobre PORTB
#define LCD_ENABLE_PIN  PIN_B0
#define LCD_RS_PIN      PIN_B1
#define LCD_RW_PIN      PIN_B2
#define LCD_DATA4       PIN_B4
#define LCD_DATA5       PIN_B5
#define LCD_DATA6       PIN_B6
#define LCD_DATA7       PIN_B7

#include <lcd.c>

void main() {
   int16 segundos = 0;

   // TODO 1: Inicializar el módulo LCD con lcd_init()
   

   // TODO 2: Mostrar en la fila 1 el título "HardCBA PIC16F84"
   

   while(TRUE) {
      // TODO 3: Posicionar el cursor en la fila 2 (lcd_gotoxy(1, 2))
      // e imprimir el contador de tiempo transcurrido usando printf(lcd_putc, ...)
      

      delay_ms(1000);
      segundos++;
   }
}
