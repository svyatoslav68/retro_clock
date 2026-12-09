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
#include "init2_test.h"
#include "button.h"
#include "beeper.h"
#include "test.h"
#include "timer_queue.h"

//extern  int8_t number_flash_digit; // Номер мигающего разряда
volatile typemode  mode = viewclock;


void init() {
	/* Установка портов ввода/вывода */
	//DIRECT_LEDS_PINBOARD = 0x0F; /* Младшие разряды на ввод, старшие на вывод */
	//PORT_LEDS_PINBOARD = 0x0F; /* Подтягиваем вводные разряды порта */
	/* Установка параметров внешних прерываний */
	MCUCR |= (1 << ISC10); // Срабатывание по каждому фронту от кнопки
	MCUCR &= ~(1 << ISC11);
	MCUCSR |= (1 << ISC2); // Срабатывание по спаду от датчика секундных импульсов
	GIFR |= (1 << INTF1)|(1 << INTF2);
	GICR |= (1 << INT1)|(1 <<INT2);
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
#if defined(DISPLAY_IN12)
	init_serial_port();
	init_blinking();
#endif 
	init();
	init_encoder();
	init_task_queue();
	init_timer_queue();
#ifdef DEBUG_INT0
	init_test();
#else 
	start_timer0();
	start_timer1();
#endif    
#if defined(DISPLAY_IN12)
add_new_task_with_delay(comp_time_alarm, 500, 500);
add_new_task_with_delay(blinking_digits, 2000,2000);
add_new_task_with_delay(blinking_lamps, 3000, 3000);
#elif defined(DISPLAY_LED_7SEG)
init_timer_queue_with_tasks();
#endif
	/* Replace with your application code */
    while (1) 
    {
		//reading_encoder();
		task_manager();
    }
}

