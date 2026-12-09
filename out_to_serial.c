/*
 * out_to_serial.c
 *
 * Created: 19.07.2026 17:37:53
 * Функции для вывода данных в последовательный порт
 *  Author: Святослав
 */ 

#include <avr/io.h>
#include <stddef.h>
#include "out_to_serial.h"

#if defined(__AVR_ATmega16A__) 
#define DDR_SERIAL DDRA
#define PORT_SERIAL PORTA
#define PIN_DATA_SERIAL PORTA0
#define PIN_SYNC_SERIAL PORTA1
#define PIN_TRIGGER_SERIAL PORTA2
#endif
#if defined(__AVR_ATmega8A__)
#define DDR_SERIAL DDRB
#define PORT_SERIAL PORTB
#define PIN_DATA_SERIAL PORTB0
#define PIN_SYNC_SERIAL PORTB1
#define PIN_TRIGGER_SERIAL PORTB2
#endif
#define LENGTH_SERIAL_REGISTER 8
#define NUMBER_BYTE_SERIAL_REGISTER 2

void init_serial_port(){
	DDR_SERIAL |= (1 << PIN_DATA_SERIAL) | (1 << PIN_SYNC_SERIAL) | (1 << PIN_TRIGGER_SERIAL);
	//PORT_SERIAL &= ~((1 << PIN_DATA_SERIAL) | (1 << PIN_SYNC_SERIAL) | (1 << PIN_TRIGGER_SERIAL));
	if (NUMBER_BYTE_SERIAL_REGISTER == 1){
		output_byte(0x00);
	}
	else {
		output_word(0x0000);
	}
}

void output_bit(const uint8_t bit){
	PORT_SERIAL &= ~(1 << PIN_DATA_SERIAL);
	if (bit) {
		//PORT_SERIAL |= (1 << PIN_DATA_SERIAL);
		PORT_SERIAL |= (1 << PIN_DATA_SERIAL);
	}
	else {
		//PORT_SERIAL &= ~(1 << PIN_DATA_SERIAL);
		PORT_SERIAL &= ~(1 << PIN_DATA_SERIAL);
	}
	//PORT_SERIAL |= (1 << PIN_SYNC_SERIAL);
	PORT_SERIAL |= (1 << PIN_SYNC_SERIAL);
	//PORT_SERIAL &= ~(1 << PIN_SYNC_SERIAL);
	PORT_SERIAL &= ~(1 << PIN_SYNC_SERIAL);
}

void output_byte(const uint8_t byte){
	for (uint8_t i = 0; i < LENGTH_SERIAL_REGISTER; ++i) {
		output_bit(byte & (1 << i));
	}
	PORT_SERIAL |= (1 << PIN_DATA_SERIAL);
	PORT_SERIAL &= ~(1 << PIN_DATA_SERIAL);
	PORT_SERIAL |= (1 << PIN_TRIGGER_SERIAL);
	PORT_SERIAL &= ~(1 << PIN_TRIGGER_SERIAL);
}

void output_word(const uint16_t word){
	for (uint8_t i = 0; i < 2*LENGTH_SERIAL_REGISTER; ++i) {
		uint16_t tmp = word & (0b0000000000000001 << i);
		if(tmp){
			output_bit(0x01U);
		}
		else{
			output_bit(0x00U);
		}
		//output_bit((uint8_t)(word & (0b0000000000000001 << i)?0x0001:0x0000));
	}
	/*PORT_SERIAL |= (1 << PIN_SYNC_SERIAL);
	PORT_SERIAL &= ~(1 << PIN_SYNC_SERIAL);
	
	PORT_SERIAL |= (1 << PIN_SYNC_SERIAL);
	PORT_SERIAL &= ~(1 << PIN_SYNC_SERIAL);
*/
	PORT_SERIAL |= (1 << PIN_TRIGGER_SERIAL);
	PORT_SERIAL |= (1 << PIN_TRIGGER_SERIAL);
	PORT_SERIAL &= ~(1 << PIN_TRIGGER_SERIAL);
	PORT_SERIAL &= ~(1 << PIN_TRIGGER_SERIAL);
}

/*void output_word(const uint16_t word){
	uint16_t tmp = 0x0000;
	tmp = word & 0x00ff;
	output_byte((uint8_t)*(&tmp + 1));
	tmp = word & 0xff00;
	output_byte((uint8_t)*(&tmp));
}*/
