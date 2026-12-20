/*
 * clock.c
 *
 * Created: 08.03.2026 20:40:44
 *  Author: svjat
 */ 
#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/eeprom.h>
#include "beeper.h"

#include "data_to_display.h"
#include "test.h"
#include "encoder.h"
#include "clock.h"

#define FLAG_ALARM 0
//#define FLAG_NOTALARM 1
#define FLAG_TIMER 2
#define FLAG_NOTTIMER 3

#define NUMBER_MINUTES_FOR_REPEAT_BELL 5
#define NUMBER_MAX_REPEATS 3               /*Максимальное количество повторов будильника */

volatile int8_t clock_array[LENGTH_ARRAY] = {7, 30, 0};
//volatile uint8_t byte_minutes = 0x00;
volatile int8_t alarm_array[LENGTH_ARRAY] = {12, 22, 0};
//volatile uint8_t byte_minutes_alarm = 0x00;
volatile int8_t timer_array[LENGTH_ARRAY] = {0, 10, 0};
volatile uint8_t number_flash_digit = 0; // // Переменная, в которой значения бит определяют мигает или не мигает соотвествующий разряд

extern uint8_t eeprom_alarm[LENGTH_ARRAY];
extern uint8_t eeprom_timer[LENGTH_ARRAY];

extern typemode  mode;


volatile uint8_t flags = 0x00;

void init_port_timer(){
	DIRECT_CTRL_TIMER &= ~(1 << PIN_CLOCK_TIMER);
	PORT_CTRL_TIMER |= (1 << PIN_CLOCK_TIMER);
}

void init_port_input_sec(){
	DIRECT_PORT_SEC &= ~(1 << PIN_SEC);
	PORT_SEC |= (1 << PIN_SEC);
}

void init_clock(){
	eeprom_read_block((void *)alarm_array, (void *)eeprom_alarm, LENGTH_ARRAY - 1);
	eeprom_read_block((void *)timer_array, (void *)eeprom_timer, LENGTH_ARRAY - 1);
#if defined(DISPLAY_IN12)
	display_array();
#endif
}

void save_alarm_to_eeprom(){
	eeprom_write_block((void *)alarm_array, (void *)eeprom_alarm, LENGTH_ARRAY - 1);
}

void save_timer_to_eeprom(){
	/* Запоминание установленного значения в EEPROM.
	Запоминание происходит только, если запоминаемое значение отличается от уже запомненного */
	uint8_t old_timer_array[LENGTH_ARRAY] = {0, 0, 0};
	eeprom_read_block((void *)old_timer_array, (void *)eeprom_timer, LENGTH_ARRAY - 1);
	for (uint8_t i = 0; i < LENGTH_ARRAY - 1; i++) {
		if (old_timer_array[i] != timer_array[i]){
			eeprom_write_block((void *)timer_array, (void *)eeprom_timer, LENGTH_ARRAY - 1);
			break;
		}
	}
}

//void inc_clock_minute();

void start_timer1(){
	TCNT1 = 0x00; // Сброс счетчика
	TCCR1B |= (1 << WGM12);// | (1 << WGM10); // Установка режима СТС
	OCR1A = 60UL; // Счетчик секундный, поэтому после 60 секунд сброс счетчика
    OCR1B = 1UL;
	TIFR = (1 << OCF1A);//|(1 << OCF1B);
	TIMSK |= (1 << OCIE1A);//|(1 << OCIE1B); // Разрешение прерывания по достижению значения сравнения
	TCCR1B |= CLOCK_SELECT_BITS_TIMER1;     // Установка счёта с внешнего источника по спаду
}

ISR(TIMER1_COMPA_vect) {
	PORT_TEST |= (1 << ONE_PIN_TEST1);
	if (mode & (1 << COUNT_CLOCK_BIT)) {
	/*  Счёт времени происходит в всех режимах кроме режимов установки времени */
		//inc_clock_minute();
		if (++*(clock_array + 1) == 60) {
			*(clock_array + 1) = 0x00;
			if (++(*clock_array) == 24)	{
				*clock_array = 0x00;
			}
		}
		/* ---------------------------- */
		if ((clock_array[0] == alarm_array[0]) && (alarm_array[1] == clock_array[1])){
			flags |= (1 << FLAG_ALARM);
		}
		else {
			flags &= ~(1 << FLAG_ALARM);
		}
	}
	//if ((mode & (1 << COUNT_TIMER_BIT)) && 	(PIN_CTRL_TIMER & (1 << PIN_CLOCK_TIMER))) {
	if ((mode & (1 << COUNT_TIMER_BIT)) && 	(PINC & (1 << PINC6))) {
		/* dec_timer_minute(); */
		if (--*(timer_array + 1) == -1) {
			*(timer_array + 1) = 59;
			if (--(*timer_array) == -1)	{
				*timer_array = 0x00;
			}
		}
		/* -------------------------------*/
		if ((timer_array[0] == 0) && (timer_array[1] == 0)){
			flags |= (1 << FLAG_TIMER);
			flags &= ~(1 << FLAG_NOTTIMER);
		}
	}
	PORT_TEST &= ~(1 << ONE_PIN_TEST1);
#if defined(DISPLAY_IN12)
	display_array();
#endif
}

ISR(INT0_vect) {
	/* Для того чтобы таймер считал каждую секунду, нужно секундный генератор 
	 * подать на вход прерывания. Функция будет выполняться каждую секунду */
	if ((mode & (1 << COUNT_TIMER_BIT)) &&
		 !(PIN_CTRL_TIMER & (1 << PIN_CLOCK_TIMER))) {
		if (--*(timer_array + 1) == -1) {
			*(timer_array + 1) = 59;
			if (--(*timer_array) == -1)	{
				*timer_array = 0x00;
			}
		}
		/* -------------------------------*/
		if ((timer_array[0] == 0) && (timer_array[1] == 0)){
			flags |= (1 << FLAG_TIMER);
			flags &= ~(1 << FLAG_NOTTIMER);
		}
#if defined(DISPLAY_IN12)
		display_array();
#endif
    }
}

void change_minute(int8_t direct){
	*(clock_array + 1) += direct;	
		if (*(clock_array + 1) == 60) {
			*(clock_array + 1) = 0;
		}
		if (*(clock_array +1 ) == -1) {
			*(clock_array + 1) =59;
		}
}

void change_hour(int8_t direct){
	*clock_array += direct;
		if (*clock_array == 24) {
			*clock_array = 0;
		}
		if (*clock_array == -1) {
			*clock_array = 23;
		}
}

void change_alarm_minute(int8_t direct, int8_t changed_hour){
	*(alarm_array + 1) += direct;
	if (*(alarm_array + 1) == 60) {
		*(alarm_array + 1) = 0;
		if (changed_hour)
			change_alarm_hour(1);
	}
	if (*(alarm_array +1 ) == -1) {
		*(alarm_array + 1) =59;
	}
}

void change_alarm_hour(int8_t direct){
	*(alarm_array) += direct;
	if (*(alarm_array) == 24) {
		*(alarm_array) = 0;
	}
	if (*(alarm_array) == -1) {
		*(alarm_array) =23;
	}
}

void change_alarm_on(int8_t direct){
	*(alarm_array + 2) += direct;
	*(alarm_array + 2) %= 2;
}

void change_timer_minute(int8_t direct){
	*(timer_array + 1) += direct;
	if (*(timer_array + 1) == 60) {
		*(timer_array + 1) = 0;
	}
	if (*(timer_array +1 ) == -1) {
		*(timer_array + 1) =59;
	}
}

void change_timer_hour(int8_t direct){
	*(timer_array) += direct;
	if (*(timer_array) == 24) {
		*(timer_array) = 0;
	}
	if (*(timer_array) == -1) {
		*(timer_array) =23;
	}
}

void change_timer_on(int8_t direct){
	*(timer_array + 2) += direct;
	*(timer_array + 2) %= 2;
}

void comp_time_alarm(){
	static uint8_t current_repeat = 0;
	if (mode & (1 << COUNT_ALARM_BIT)){
		if (flags & (1 << FLAG_ALARM)){
			//flags &= ~(1 << FLAG_ALARM);
			if(mode & (1 << COUNT_ALARM_BIT)){
				beeper_on();
				setmode(alarm);
				return;
			}
		}
	}
	if(mode == alarm){
		if (!(flags & (1 << FLAG_ALARM))) {
			 beeper_off();
			 if (++current_repeat > NUMBER_MAX_REPEATS){
				 /* Увеличиваем счётчик повторных срабатываний будильника и проверяем, 
				 не превысил ли он максимальное количество срабатываний. 
				 Если превысил, то сбрасываем этот счетчик и устанавливаем простой режим часов */
				 current_repeat = 0;
				 setmode(viewclock);
				 *(alarm_array + 2) = 0;
			 }
			 else {
				 /* Если будильник не выключен, то добавляем время к будильнику и опять включаем его */
				  for (uint8_t i = 0; i < NUMBER_MINUTES_FOR_REPEAT_BELL; ++i) {
					  change_alarm_minute(1, 1);
				  }
				 setmode(viewclock_waitalarm);
			 }
			 return;
		}
	}
	if (flags & (1 << FLAG_TIMER)){
		flags &= ~(1 << FLAG_TIMER);
        if (mode & (1 << COUNT_TIMER_BIT)){
            beeper_on();
            setmode(alarmtimer);
        }
	}
}

void setmode(typemode newmode){
	extern uint8_t displayed_dot;
	/* При установке нового режима, если этот новый режим counttimer, то
	   между часами и единицами светится только верхняя лампа. Во всех 
	   других режимах светятся обе лампы. */
	if (newmode & (1 << ALTERNATING_FLASHING_LAMPS_BIT)){
#if defined(DISPLAY_IN12)
		PORT_BLINKING |= (1 << BLINK_DIGIT_HOURS) | (1 << BLINK_DIGIT_MINUTES) |\
			(1 << BLINK_LAMP_TOP) | (1 << BLINK_LAMP_BOTTOM);
		PORT_BLINKING &= ~(1 << BLINK_LAMP_BOTTOM);
#endif
		displayed_dot = 0b00000001;
	}
	else {
#if defined(DISPLAY_IN12)
		PORT_BLINKING |= (1 << BLINK_DIGIT_HOURS) | (1 << BLINK_DIGIT_MINUTES) |\
			(1 << BLINK_LAMP_TOP) | (1 << BLINK_LAMP_BOTTOM);
#endif
		displayed_dot = 0b00000011;
	}
	if (newmode & (1 << COUNT_TIMER_BIT)) {
		/* Если в устанавливаемом режиме используется счет по секундам (а не по минутам),
		то разрешаются прерывания INT0. В этом режиме секундные импульсы обрабатываются 
		обработчиком внешних прерываний. ВО всех остальных режимах секундные импульсы подаются
		на счетный вход таймера. */
		GICR |= (1 <<INT0);
	}
	else {
		GICR &= ~(1 <<INT0);
	}
	if ((!(mode & (1 << SETTINGS_BIT))) && (newmode & (1 << SETTINGS_BIT))) {
		/* Если в текущем режиме енкодер был выключен, а в устанавливаемом будет использоваться, то включаем энкодер */
		enable_encoder();
		goto SETTINGS_NEWMODE;
	}
	if ((mode & (1 << SETTINGS_BIT)) && (!(newmode & (1 << SETTINGS_BIT)))) {
		/* Если в текущем режиме енкодер использовался, а в устанавливаемом не будет, то выключаем энкодер */
		disable_encoder();
	}
	SETTINGS_NEWMODE:
	mode = newmode;
	number_flash_digit &= 0xf0;
	for (uint8_t i = 0; i < DIGIT_FOR_NUMBER; ++i) {
		// Здесь устанавливается глобальная переменная number_flash_digit из значения mode
		number_flash_digit |= ((mode & (1 << FLASH_DIGIT_MINUTES_BIT)) >> FLASH_DIGIT_MINUTES_BIT) << i;
		number_flash_digit |= ((mode & (1 << FLASH_DIGIT_HOURS_BIT)) >> FLASH_DIGIT_HOURS_BIT) << (i + DIGIT_FOR_NUMBER);
	}
#if defined(DISPLAY_IN12)
	display_array();
#endif
}
