/*
 * button.c
 * Здесь будет код, необходимый для обработки нажатия кнопок
 * Created: 06.03.2023 13:04:25
 *  Author: slava
 */ 

#include <avr/io.h>
#include <avr/interrupt.h>
#include <stddef.h>
#include "main.h"
#include "RTOS.h"
#include "ctrl_timer.h"
#include "data_to_display.h"
#include "encoder.h"
#include "button.h"
#include "clock.h"
#include "beeper.h"
#include "timer_queue.h"
#include "test.h"
//#include "tasks.h"


//extern volatile type_queue timer_tasks;// = {timer_queue, 0};
#define FLAG_BUTTON_PRESSED 0
#define FLAG_LONGTIME_BUTTON 1

static uint8_t flags_button = 0x00;
extern uint8_t displayed_dot;


ISR(INT1_vect)
{
	/* Отключим прерывание. Включим после срабатывания таймера. */
	GICR &= ~(1 << INT1);
	//PORT_TEST |= (1 << ONE_PIN_TEST2);
	/* Прерывание от кнопки ставит в очередь процедуру чтения состояния кнопки, 
	которая будет определеять состояние после задержки в 30мс */
	queue_node_t read_button_after_delay = {read_button, DELAY_ANTIDREBEZG, 0};
	add_new_task(read_button_after_delay);
}

void init_port_button(){
	DIRECT_BUTTONS &= ~(1 << PIN_BUTTON);
	PORT_BUTTONS |= (1 << PIN_BUTTON);
}

void clicked_button2()
/* Функция выполняется при click'е на кнопку */
{
	extern const typemode  mode;
	switch (mode)
	{
		case viewclock:
		case notalarm:
			setmode(viewalarm);
			break;
		case viewclock_waitalarm:
			setmode(viewalarm_waitalarm);
			break;
		case viewclock_waittimer:
			setmode(viewalarm_waittimer);
			break;
		case viewalarm:
			init_clock();
			setmode(viewtimer);
			break;
		case viewalarm_waitalarm:
			setmode(viewtimer_waitalarm);
			break;
		case viewalarm_waittimer:
			setmode(viewtimer_waittimer);
			break;
		case viewtimer:
			setmode(viewclock);
			break;
		case viewtimer_waitalarm:
			setmode(viewclock_waitalarm);
			break;
		case viewtimer_waittimer:
			setmode(viewclock_waittimer);
			break;
		case alarmtimer:
			beeper_off();
			init_clock();
			setmode(viewtimer);
			break;
		case setclockminutes:
			setmode(setclockhours);
#if defined(DISPLAY_LED_7SEG)
			next_flash_digit();
#endif
			break;
		case setclockhours:
			setmode(setclockminutes);
#if defined(DISPLAY_LED_7SEG)
			next_flash_digit();
#endif
			break;
		case setalarmminutes:
			setmode(setalarmhours);
#if defined(DISPLAY_LED_7SEG)
			next_flash_digit();
#endif
			break;
		case setalarmhours:
			setmode(setalarm_on);
#if defined(DISPLAY_LED_7SEG)
			next_flash_digit();
#endif
			break;
		case setalarm_on:
			setmode(setalarmminutes);
#if defined(DISPLAY_LED_7SEG)
			next_flash_digit();
#endif
			break;
		case settimerminutes:
			setmode(settimerhours);
#if defined(DISPLAY_LED_7SEG)
			next_flash_digit();
#endif
			break;
		case settimerhours:
			setmode(settimer_on);
#if defined(DISPLAY_LED_7SEG)
			next_flash_digit();
#endif
			break;	
		case settimer_on:
			setmode(settimerminutes);	
#if defined(DISPLAY_LED_7SEG)
			next_flash_digit();
#endif
			break;	
		case alarm:
		    setmode(notalarm);
			beeper_off();
			break;
		default:
			break;
	}
}

void long_pressed_button()
/* Функция выполняется в результате длинного нажатия на кнопку */
{
	extern const int8_t alarm_array[LENGTH_ARRAY];
	extern const int8_t timer_array[LENGTH_ARRAY];
	//PORT_LEDS_PINBOARD ^= (1 << PORT_TEST);
    //stop_flashing();
	extern const typemode  mode;
	switch(mode) {
		case viewclock:
		case viewclock_waitalarm:
		case viewclock_waittimer:
		case notalarm:
			setmode(setclockminutes);
			enable_encoder();
#if defined(DISPLAY_LED_7SEG)
			next_flash_digit();
#endif
			break;
		case viewalarm:
		case viewalarm_waitalarm:
		case viewalarm_waittimer:
			setmode(setalarmminutes);
			//start_timer1();
			enable_encoder();
#if defined(DISPLAY_LED_7SEG)
			next_flash_digit();
#endif
			break;
		case viewtimer:
		case viewtimer_waitalarm:
		case viewtimer_waittimer: 	 
			setmode(settimerminutes);
			init_clock();
			enable_encoder();
#if defined(DISPLAY_LED_7SEG)
			next_flash_digit();
#endif
			break;
		case setclockminutes:
		case setclockhours:
			setmode(viewclock);
			disable_encoder();
#if defined(DISPLAY_LED_7SEG)
			stop_flashing();
#endif
			break;
		case setalarmminutes:
		case setalarmhours:
		case setalarm_on:
			if (*(alarm_array + 2))
				setmode(viewalarm_waitalarm);
			else
				setmode(viewalarm);
			disable_encoder();
			save_alarm_to_eeprom();
#if defined(DISPLAY_LED_7SEG)
			stop_flashing();
#endif
			break;
		case settimerminutes:
		case settimerhours:
		case settimer_on:
			if (*(timer_array + 2))
				setmode(viewtimer_waittimer);
			else
				setmode(viewtimer);
			disable_encoder();
			save_timer_to_eeprom();
#if defined(DISPLAY_LED_7SEG)
			stop_flashing();
#endif
			break;
		case alarm:
			/*mode = notalarm;
			beeper_off();
			break;*/
		default:
			;	
	}
}

void definition_longtime()
/* Функция выполняется после задержки на длинное  нажатие.
 * Если кнопка еще числится нажатой, то соответствующая функция 
 * добавляется в очередь задач */
{
    if (flags_button & (1 << FLAG_BUTTON_PRESSED)) {
		flags_button |= (1 << FLAG_LONGTIME_BUTTON);
		add_task(pisk);
        add_task(long_pressed_button);
    }
	//PORT_TEST &= ~(1 << ONE_PIN_TEST3);
}

void read_button()
/* Функция выполняется после задержки, направленной на отсечение
 * дребезга. Если определяется, что произошел click, т.е. нажатие
 * и быстрое отпускание кнопки, то соответствующая функция добавляется
 * в очередь задач */
{
	/* Включаем внешнее прерывание */
	GIFR |= (1 << INTF1);
	GICR |= (1 << INT1);
	if (PIN_BUTTONS & (1 << PIN_BUTTON)) /* Если кнопка отжата */
	{
		/* Сбрасываем флаг  нажатия */
		flags_button &= ~(1 << FLAG_BUTTON_PRESSED);
		if (!(flags_button & (1 << FLAG_LONGTIME_BUTTON))) { /* Если не зафиксировано долгое  нажатие */
            add_task(clicked_button2);
        }
		/* В любом случае, при отпускании кнопки сбрасываем флаг длинного нажатия*/
		delete_task_from_queue(definition_longtime);
		flags_button &= ~(1 << FLAG_LONGTIME_BUTTON); 
	}
    else {
		flags_button |= (1 << FLAG_BUTTON_PRESSED);
		/*PORT_TEST &= ~(1 << ONE_PIN_TEST3);
		PORT_TEST |= (1 << ONE_PIN_TEST3);*/
		add_new_task_with_delay(definition_longtime, TIME_LONG_PRESS_BUTTON, 0);
    }
	//PORT_TEST &= ~(1 << ONE_PIN_TEST2);
}



