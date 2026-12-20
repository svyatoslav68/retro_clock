/*
 * retro_clock.c
 *
 * Created: 12.07.2026 22:47:45
 * Author : svjat
 */ 
#include <avr/interrupt.h>
#include <stddef.h>

#include "main.h"
#include "data_to_display.h"
#include "RTOS.h"
#include "ctrl_timer.h"
#include "clock.h"
#include "encoder.h"
#include "button.h"
#include "beeper.h"
#include "test.h"
#include "timer_queue.h"
#include "analog_comparator.h"
#if defined(DISPLAY_IN12)
#include "out_to_serial.h"
#endif

//extern  int8_t number_flash_digit; // Номер мигающего разряда
volatile typemode  mode = viewclock;
/* mode объявлена в следующих файлах:
		button.c	:const in functions clicked_button2() and long_pressed_button()
		clock.c		:
		data_to_display.c :const
		encoder.c	:const
		*/


void init_ext_interrupt() {
	/* Установка параметров внешних прерываний */
	/* INT1 используется для подключения кнопки */
	MCUCR |= (1 << ISC10); // Срабатывание по каждому фронту от кнопки
	MCUCR &= ~(1 << ISC11);
	/* На вход INT0 подается генератор секундных импульсов */
	MCUCR &= ~(1 << ISC00); // Срабатывание по спаду от датчика секундных импульсов
	MCUCR |= (1 << ISC01);
	//MCUCSR |= (1 << ISC2); // Срабатывание по спаду от датчика секундных импульсов
	GIFR |= (1 << INTF1)|(1 << INTF0);
	GICR |= (1 << INT1);//|(1 <<INT0);
	GICR &= ~(1 <<INT0);
	SEI_M16;
}

int main(void)
{
	
#if defined(DISPLAY_LED_7SEG)
	init_display();
#endif
	//number_flash_digit = 0;
	//init_test_timer_queue();
	init_clock();
	init_beeper();
	init_port_button();
	init_port_input_sec();
#if defined(DISPLAY_IN12)
	init_serial_port();
	init_blinking();
	display_array();
#endif 
	init_ext_interrupt();
	init_encoder();
	init_task_queue();
	init_timer_queue();
#ifdef DEBUG_INT0
	init_test();
#else 
	start_timer0();
	start_timer1();
#endif    
init_comparator();
add_new_task_with_delay(comp_time_alarm, 500, 500);
add_new_task_with_delay(blinking_digits, 2000,2000);
add_new_task_with_delay(blinking_lamps, 3000, 3000);
#if defined(DISPLAY_LED_7SEG)
init_timer_queue_with_tasks();
#endif
	/* Replace with your application code */
    while (1) 
    {
		//reading_encoder();
		task_manager();
    }
}

