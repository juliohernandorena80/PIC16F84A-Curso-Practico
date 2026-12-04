#include <16F84A.h>
#fuses XT, NOWDT, PUT, NOPROTECT
#use delay(clock=4000000)

// Mapeo compatible con el driver lcd.c de CCS en modo de 4 bits.
#define LCD_ENABLE_PIN  PIN_B0
#define LCD_RS_PIN      PIN_B1
#define LCD_RW_PIN      PIN_B2
#define LCD_DATA4       PIN_B4
#define LCD_DATA5       PIN_B5
#define LCD_DATA6       PIN_B6
#define LCD_DATA7       PIN_B7
#include <lcd.c>

void main(void) {
   int16 segundos = 0;
   lcd_init();
   lcd_putc('\f');
   lcd_gotoxy(1, 1);
   printf(lcd_putc, "HardCBA PIC16F84");

   while(TRUE) {
      lcd_gotoxy(1, 2);
      printf(lcd_putc, "Tiempo: %4Lu s", segundos);
      delay_ms(1000);
      segundos++;
   }
}
