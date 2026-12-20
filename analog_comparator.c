/*
 * anolog_comparator.c
 *
 * Created: 20.12.2026 10:53:49
 *  Author: Святослав
 */ 
#include "avr/io.h"
#include "avr/interrupt.h"
#include "main.h"
#include "analog_comparator.h"

void init_comparator(){
#if defined(DISPLAY_LED_7SEG)
	ACSR = (1 << ACD); // Выключение компаратора для 7-сегментного индикатора
#elif defined(DISPLAY_IN12)
	ACSR = 0x00; // Включение комаратора
	ACSR |= (1 << ACBG);// | //Подключение внутреннего опорного источника напряжения
	/*		(1 << ACIS1);// Генерация прерывания при переходе выхода компаратора с 1 на 0
	ACSR |= (1 << ACI);  // Сбрасываем флаг прерывания
	ACSR |=	(1 << ACIE); // Разрешение прерывание от компаратора*/
#if defined(__AVR_ATmega16A__)
	DIRECT_COMPARATOR &= ~((1 << INVERT_INPUT) | (1 << NOT_INVERT_INPUT));
	PORT_COMPARATOR &= ~((1 << INVERT_INPUT) | (1 << NOT_INVERT_INPUT));
#elif defined(__AVR_ATmega8A__)
	DIRECT_COMPARATOR &= ~(1 << INVERT_INPUT);
	PORT_COMPARATOR &= ~(1 << INVERT_INPUT);
#endif
#endif
}

ISR(ANA_COMP_vect) {
	
}