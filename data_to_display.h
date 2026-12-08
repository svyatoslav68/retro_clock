#ifndef DATA_TO_DISPLAY_H
#define DATA_TO_DISPLAY_H

#include "main.h"
#define LENGTH_ARRAY 2 /* Размер массива с отображаемыми числами */
#define DIGIT_FOR_NUMBER 2 /* Количество цифр для отображения числа */

#ifdef DISPLAY_LED_7SEG

#define COMMON_ANOD
#define PINBOARD
/* Определение констант для отображение символов на семисегментном индикаторе */
#ifdef COMMON_CATOD
#define	IND_ZERO	0b11101011	/* 0xEB Отображение "0"*/
#define	IND_ONE		0b00101000	/* 0x28 Отображение "1"*/
#define	IND_TWO		0b10110011	/* 0xB3 Отображение "2"*/
#define	IND_THREE	0b10111010	/* 0xBA Отображение "3"*/
#define	IND_FOUR	0b01111000	/* 0x78 Отображение "4"*/
#define	IND_FIVE	0b11011010	/* 0xDA Отображение "5"*/
#define	IND_SIX		0b11011011	/* 0xCB Отображение "6"*/
#define	IND_SEVEN	0b10101000	/* 0xA8 Отображение "7"*/
#define	IND_EIGHT	0b11111011	/* 0xFB Отображение "8"*/
#define	IND_NINE	0b11111010	/* 0xFA Отображение "9"*/
#define	IND_DOT		0b00000100	/* 0x80 Отображение "."*/
#define	IND_MINUS	0b00010000	/* 0x40 Отображение "-"*/
#define IND_CEL		0b11110000  /* 0x63 Отображение знака градус */
#define IND_E		0b11010011
#define IND_R		0b00010001
#define IND_S		0b11011010  /* 0x6B Отображение "S" */
#define IND_H       0b01111001  /* 0x76 Отображение "H" */
#define IND_T       0b01010011  /* 0x78 Отображение "t" */
#define IND_CLEAR	0b00000000
#endif  /* COMMON_CATOD */
#ifdef COMMON_ANOD
#define	IND_ZERO	0b00010100	/* 0x14 Отображение "0"*/
#define	IND_ONE		0b11010111	/* 0xD7 Отображение "1"*/
#define	IND_TWO		0b01001100	/* 0x4C Отображение "2"*/
#define	IND_THREE	0b01000101	/* 0x45 Отображение "3"*/
#define	IND_FOUR	0b10000111	/* 0x87 Отображение "4"*/
#define	IND_FIVE	0b00100101	/* 0x25 Отображение "5"*/
#define	IND_SIX		0b00100100	/* 0x24 Отображение "6"*/
#define	IND_SEVEN	0b01010111	/* 0x57 Отображение "7"*/
#define	IND_EIGHT	0b00000100	/* 0x04 Отображение "8"*/
#define	IND_NINE	0b00000101	/* 0x05 Отображение "9"*/
#define	IND_DOT		0b11111011	/* 0xFB Отображение "."*/
#define	IND_MINUS	0b11101111	/* 0xEF Отображение "-"*/
#define IND_CEL		0b00001111  /* 0x0F Отображение знака градус */
#define IND_E		0b00101100
#define IND_R		0b11101110
#define IND_S		0b00100101  /* 0x25 Отображение "S" */
#define IND_H       0b10000110  /* 0x86 Отображение "H" */
#define IND_T       0b10101100  /* 0xAC Отображение "t" */
#define IND_CLEAR	0b11111111
#endif /* COMMON_ANOD */
#ifdef BOARD
#define	IND_ZERO	0b00111111	/* 0x3F Отображение "0"*/
#define	IND_ONE		0b00000110	/* 0x06 Отображение "1"*/
#define	IND_TWO		0b01011011	/* 0x5B Отображение "2"*/
#define	IND_THREE	0b01001111	/* 0x4F Отображение "3"*/
#define	IND_FOUR	0b01100110	/* 0x66 Отображение "4"*/
#define	IND_FIVE	0b01101101	/* 0x6D Отображение "5"*/
#define	IND_SIX		0b01111101	/* 0x7D Отображение "6"*/
#define	IND_SEVEN	0b00000111	/* 0x07 Отображение "7"*/
#define	IND_EIGHT	0b01111111	/* 0xEF Отображение "8"*/
#define	IND_NINE	0b01101111	/* 0x6F Отображение "9"*/
#define	IND_DOT		0b10000000	/* 0x80 Отображение "."*/
#define	IND_MINUS	0b01000000	/* 0x40 Отображение "-"*/
#define IND_CEL		0b01100011  /* 0x63 Отображение знака градус */
#define IND_E		0b01111001
#define IND_R		0b01010000
#define IND_S		0b01101101  /* 0x6B Отображение "S" */
#define IND_H       0b01110110  /* 0x76 Отображение "H" */
#define IND_T       0b01111000  /* 0x78 Отображение "t" */
#define IND_CLEAR	0b00000000
#define ON_DIGIT 	0b10000000
#endif
#endif //DISPLAY_LED_7SEG

void display_array(void);
#if defined(DISPLAY_LED_7SEG)
void init_display(void);
void next_flash_digit(void);
void flash_digiting(void);
void stop_flashing();
void flash_dot();
#elif defined(DISPLAY_IN12)
void blinking_lamps(void);
void blinking_digits(void);
void init_blinking();
#endif

/* Назначаем порты, отвественные за вывод на дисплей */
#if defined(DISPLAY_LED_7SEG)
	#if defined(__AVR_ATmega16A__)
		#define DIRECT_DISPLAY DDRA
		#define PORT_DISPLAY PORTA
		#define DIRECT_DIGITS DDRB
		#define PORT_DIGITS PORTB
		/* Порты контроллера, используемые для включения разрядов индикатора */
		#define PORT_DIGIT_0 4
		#define PORT_DIGIT_1 5
		#define PORT_DIGIT_2 6
		#define PORT_DIGIT_3 7
	#endif //__AVR_ATmega16A__ 
#elif defined(DISPLAY_IN12)
	#if defined(__AVR_ATmega16A__)
		#define DIRECT_BLINKING DDRA
		#define PORT_BLINKING PORTA
		#define BLINK_DIGIT_HOURS PORTA4
		#define BLINK_DIGIT_MINUTES PORTA5
		#define BLINK_LAMP_TOP PORTA6
		#define BLINK_LAMP_BOTTOM PORTA7
	#elif defined(__AVR_ATmega8A__)
		#define DIRECT_BLINKING DDRB
		#define PORT_BLINKING PORTB
		#define BLINK_DIGIT_HOURS PORTB4
		#define BLINK_DIGIT_MINUTES PORTB5
		#define BLINK_LAMP_TOP PORTB6
		#define BLINK_LAMP_BOTTOM PORTB7
	#endif
#endif //DISPLAY_IN12

#define NUMBER_DIGIT 4 /* Число разрядов индикатора */


#endif // DATA_TO_DISPLAY_H
