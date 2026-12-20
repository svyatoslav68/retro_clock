/*
 * analog_comparator.h
 *
 * Created: 20.12.2026 10:54:27
 *  Author: Святослав
 */ 


#ifndef ANALOG_COMPARATOR_H_
#define ANALOG_COMPARATOR_H_

#if defined(__AVR_ATmega16A__)
#define DIRECT_COMPARATOR DDRB
#define PORT_COMPARATOR PORTB
#define NOT_INVERT_INPUT PORTB2
#define INVERT_INPUT PORTB3
#elif defined(__AVR_ATmega8A__)
#define DIRECT_COMPARATOR DDRD
#define PORT_COMPARATOR PORTD
#define NOT_INVERT_INPUT PORTD6
#define INVERT_INPUT PORTD7
#endif

void init_comparator();

#endif /* ANALOG_COMPARATOR_H_ */