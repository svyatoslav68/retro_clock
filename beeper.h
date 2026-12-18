/*
 * beeper.h
 *
 * Created: 11.05.2026 10:10:07
 *  Author: Святослав
 */ 


#ifndef BEEPER_H_
#define BEEPER_H_

#if defined(__AVR_ATmega16A__)
#define PORT_BEEPER PORTC
#define DDR_BEEPER DDRC
#define PIN_BEEPER PORTC0
#elif defined(__AVR_ATmega8A__)
#define PORT_BEEPER PORTB
#define DDR_BEEPER DDRB
#define PIN_BEEPER PORTB0
#endif
#define NUMBER_TAKTS_FOR_PISK 100

void init_beeper();
void beeper_on();
void beeper_off();
void pisk();

#endif /* BEEPER_H_ */