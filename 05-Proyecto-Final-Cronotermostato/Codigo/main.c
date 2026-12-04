#include <16F84A.h>
#fuses HS, NOWDT, PUT, NOPROTECT
#use delay(clock=20000000)
#use rs232(baud=9600, xmit=PIN_A4, bits=8, parity=N, stream=UART)

#define DIGITO_0 PIN_A0
#define DIGITO_1 PIN_A1
#define DIGITO_2 PIN_A2
#define PWM_CALOR PIN_A3
#define SENSOR_RC PIN_A4

#define SET_PIN PIN_B0
#define EEPROM_SETPOINT 0
#define LOG_PRIMERO 1
#define LOG_ULTIMO 55
#define META_PRIMERO 56
#define META_SLOTS 4

const int8 SEGMENTOS[10] = {
   0x3F, 0x06, 0x5B, 0x4F, 0x66,
   0x6D, 0x7D, 0x07, 0x7F, 0x6F
};

volatile int1 set_pedido = FALSE;
int16 temperatura_decimas = 230;
int8 consigna_c = 23;
int8 direccion_log = LOG_PRIMERO;
int8 secuencia_meta = 0;
int8 ranura_meta = 3;
int1 calefaccion_activa = FALSE;

#INT_EXT
void isr_boton_set(void) {
   set_pedido = TRUE;
}

void apagar_digitos(void) {
   output_low(DIGITO_0);
   output_low(DIGITO_1);
   output_low(DIGITO_2);
}

// Los tres displays comparten RB1..RB7; el barrido también mantiene
// el PWM de RA3 activo mediante una rutina de software.
void mostrar_posicion(int8 valor, int8 posicion, int8 duty) {
   int8 fase;
   apagar_digitos();
   output_b((SEGMENTOS[valor] << 1) & 0xFE);
   if(posicion == 0) {
      output_high(DIGITO_0);
   } else if(posicion == 1) {
      output_high(DIGITO_1);
   } else {
      output_high(DIGITO_2);
   }

   for(fase = 0; fase < 100; fase++) {
      output_bit(PWM_CALOR, (fase < duty));
      delay_us(10);
   }
   apagar_digitos();
   output_low(PWM_CALOR);
}

// RB1 y RB2 son entradas de botones solo durante esta ventana de lectura;
// en el resto del barrido funcionan como las líneas de segmentos a y b.
int8 leer_botones(void) {
   int8 lectura;
   apagar_digitos();
   set_tris_b(0x07);       // RB0..RB2 entradas; RB3..RB7 mantienen su función.
   delay_us(20);
   lectura = input_b() & 0x06;
   set_tris_b(0x01);       // RB0 entrada; RB1..RB7 salidas de segmentos.
   return lectura;
}

void cargar_estado(void) {
   int8 slot;
   int8 candidato_seq;
   int8 candidato_dir;
   int8 diferencia;
   int1 encontrado = FALSE;

   consigna_c = read_eeprom(EEPROM_SETPOINT);
   if(consigna_c < 18 || consigna_c > 35) {
      consigna_c = 23;
      write_eeprom(EEPROM_SETPOINT, consigna_c);
   }

   for(slot = 0; slot < META_SLOTS; slot++) {
      candidato_seq = read_eeprom(META_PRIMERO + slot * 2);
      candidato_dir = read_eeprom(META_PRIMERO + slot * 2 + 1);
      if(candidato_seq != 0xFF &&
         candidato_dir >= LOG_PRIMERO &&
         candidato_dir <= LOG_ULTIMO) {
         if(!encontrado) {
            encontrado = TRUE;
            secuencia_meta = candidato_seq;
            direccion_log = candidato_dir;
            ranura_meta = slot;
         } else {
            diferencia = candidato_seq - secuencia_meta;
            if(diferencia > 0 && diferencia < 128) {
               secuencia_meta = candidato_seq;
               direccion_log = candidato_dir;
               ranura_meta = slot;
            }
         }
      }
   }
}

void registrar_temperatura(void) {
   int8 siguiente;
   int8 direccion_meta;

   write_eeprom(direccion_log, temperatura_decimas / 10);
   siguiente = direccion_log + 1;
   if(siguiente > LOG_ULTIMO) {
      siguiente = LOG_PRIMERO;
   }
   direccion_log = siguiente;

   ranura_meta++;
   if(ranura_meta >= META_SLOTS) {
      ranura_meta = 0;
   }
   secuencia_meta++;
   direccion_meta = META_PRIMERO + ranura_meta * 2;
   write_eeprom(direccion_meta, secuencia_meta);
   write_eeprom(direccion_meta + 1, direccion_log);
}

// Medición RC aproximada. El NTC de 10 kΩ sirve como camino de carga desde
// +5 V; el capacitor de 1 nF va del nodo RA4 a GND. Calibrar empíricamente.
void medir_temperatura(void) {
   int16 cuentas = 0;
   output_low(SENSOR_RC);
   delay_ms(1);            // Descarga el capacitor antes de cada medición.
   output_float(SENSOR_RC);
   while(!input(SENSOR_RC) && cuentas < 6000) {
      cuentas++;
   }

   if(cuentas <= 200) {
      temperatura_decimas = 180;
   } else if(cuentas >= 4000) {
      temperatura_decimas = 350;
   } else {
      temperatura_decimas = 180 + (((cuentas - 200) * 170) / 3800);
   }
}

void transmitir_temperatura(void) {
   int8 parte_entera;
   int8 parte_decimal;

   parte_entera = temperatura_decimas / 10;
   parte_decimal = temperatura_decimas - (parte_entera * 10);
   fprintf(UART, "T=%2u.%u C\r\n",
          parte_entera,
          parte_decimal);
}

void procesar_botones(void) {
   static int1 subir_armado = TRUE;
   static int1 bajar_armado = TRUE;
   int8 lectura = leer_botones();

   if(!bit_test(lectura, 1) && subir_armado) {
      delay_ms(20);
      lectura = leer_botones();
      if(!bit_test(lectura, 1)) {
         if(consigna_c < 35) {
            consigna_c++;
         }
         subir_armado = FALSE;
      }
   } else if(bit_test(lectura, 1)) {
      subir_armado = TRUE;
   }

   if(!bit_test(lectura, 2) && bajar_armado) {
      delay_ms(20);
      lectura = leer_botones();
      if(!bit_test(lectura, 2)) {
         if(consigna_c > 18) {
            consigna_c--;
         }
         bajar_armado = FALSE;
      }
   } else if(bit_test(lectura, 2)) {
      bajar_armado = TRUE;
   }
}

void main(void) {
   int8 centenas;
   int8 decenas;
   int8 unidades;
   int8 duty;
   int8 segundos = 0;
   int16 cuadros = 0;

   set_tris_a(0x10);       // RA0..RA3 salidas; RA4 comparte sensor y TX.
   set_tris_b(0x01);       // RB0/INT entrada; RB1..RB7 bus de segmentos.
   output_a(0x00);
   output_b(0x00);
   apagar_digitos();
   cargar_estado();

   ext_int_edge(H_TO_L);
   clear_interrupt(INT_EXT);
   enable_interrupts(INT_EXT);
   enable_interrupts(GLOBAL);

   while(TRUE) {
      disable_interrupts(GLOBAL);
      if(set_pedido) {
         set_pedido = FALSE;
         enable_interrupts(GLOBAL);
         write_eeprom(EEPROM_SETPOINT, consigna_c);
      } else {
         enable_interrupts(GLOBAL);
      }

      procesar_botones();

      if(temperatura_decimas < (consigna_c * 10) - 5) {
         calefaccion_activa = TRUE;
      } else if(temperatura_decimas > (consigna_c * 10) + 5) {
         calefaccion_activa = FALSE;
      }
      duty = calefaccion_activa ? 75 : 0;

      centenas = temperatura_decimas / 100;
      decenas = (temperatura_decimas / 10) % 10;
      unidades = temperatura_decimas % 10;
      mostrar_posicion(centenas, 0, duty);
      mostrar_posicion(decenas, 1, duty);
      mostrar_posicion(unidades, 2, duty);

      cuadros++;
      if(cuadros >= 300) {
         cuadros = 0;
         medir_temperatura();
         transmitir_temperatura();
         segundos++;
         if(segundos >= 60) {
            segundos = 0;
            registrar_temperatura();
         }
      }
   }
}
