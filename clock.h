                                         /* clock.h
 *
 * Created: 08.03.2026 20:41:43
 * Author: svjat
 */ 


#ifndef CLOCK_H_
#define CLOCK_H_

#define CLOCK_SELECT_BITS_TIMER1 ((1 << CS12)|(1 << CS11))

#define DIRECT_PORT_SEC DDRD
#define PORT_SEC PORTD
#define PIN_SEC PORTD2
#define DIRECT_CTRL_TIMER DDRC
#define PORT_CTRL_TIMER PORTC
#define PIN_CTRL_TIMER PINC
#if defined(__AVR_ATmega16A__)
#define PIN_CLOCK_TIMER PORTC6 /* "1" - считаем минуты, "0" - считаем секунды */
#elif defined(__AVR_ATmega8A__)
#define PIN_CLOCK_TIMER PORTC5 /* "1" - считаем минуты, "0" - считаем секунды */
#endif

//#define FLAG_READ_ENCODER 2

#define VIEW_CLOCK_BIT 0
#define VIEW_ALARM_BIT 1
#define VIEW_TIMER_BIT 2
#define COUNT_CLOCK_BIT 3
#define COUNT_ALARM_BIT 4
#define COUNT_TIMER_BIT 5
#define BELL_ALARM_BIT 6
#define BELL_TIMER_BIT 7
#define FLASH_DIGIT_MINUTES_BIT 8 
#define FLASH_DIGIT_HOURS_BIT 9 
#define FLASH_BOTTOM_LAMP_BIT 10
#define FLASH_TOP_LAMP_BIT 11
#define ALTERNATING_FLASHING_LAMPS_BIT 12
#define SETTINGS_BIT 13

typedef enum {\
			  /*viewclock,  // отображение часов
	          viewclock_waitalarm,  // отображение часов и ожидание будильника
			  viewclock_waittimer,  // отображение часов и ожидание таймера
			  viewalarm,  // отображение будильника
			  viewtimer,  // отображение таймера
			  setclockminutes,   // установка минут часов
			  setclockhours,  // установка часов часов
			  setalarmminutes,   // установка минут будильника
			  setalarmhours,   // установка часов будильника
			  setalarm_on,      // включение|выключение будильника
			  settimerminutes, // установка часов таймера
			  settimerhours, // установка минут таймера
			  settimer_on,      // включение|выключение таймера
			  alarm,		// звучание будильника
			  alarmtimer,   // Звучание таймера
			  counttimer,   // отображение таймера с отсчётом
			  notalarm	// выключение звука будильника или таймера*/
//                                                                     ┌─┬─────┰──┬───┬───┰──────┐
//---------------------------------------------------------------------│d│cba98┃76│543│210┃ code │
viewclock=          0x0C09,//отображение часов                         │0│01100┃00│001│001┃0x0C09│
viewclock_waitalarm=0x1C19,//отображение часов и ожидание будильника   │0│11100┃00│011│001┃0x1C19│
viewclock_waittimer=0x0829,//отображение часов и ожидание таймера      │0│01000┃00│101│001┃0x0829│
viewalarm=          0x000A,//отображение будильника                    │0│00000┃00│001│010┃0x000A│
viewalarm_waitalarm=0x001A,//отображение будильника и ожидание будильн.│0│00000┃00│011│010┃0x001A│
viewalarm_waittimer=0x002A,//отображение будильника и ожидание таймера │0│00000┃00│101│010┃0x002A│
viewtimer=          0x000C,//отображение таймера                       │0│00000┃00│001│100┃0x000C│
viewtimer_waitalarm=0x001C,//отображение таймера и ожидание будильника │0│00000┃00│011│100┃0x001C│
viewtimer_waittimer=0x082C,//отображение таймера и ожидание таймера    │0│01000┃00│101│100┃0x082C│
setclockminutes=    0x2101,//установка минут часов                     │1│00001┃00│000│001┃0x2101│
setclockhours=      0x2201,//установка часов часов                     │1│00010┃00│000│001┃0x2201│
setalarmminutes=    0x210A,//установка минут будильника                │1│00001┃00│001│010┃0x210A│
setalarmhours=      0x220A,//установка часов будильника                │1│00010┃00│001│010┃0x220A│
setalarm_on=        0x230A,//включение|выключение будильника           │1│x0011┃00│001│010┃0x230A│
setalarm_off=       0x330A,//                                          │ │     ┃  │   │   ┃0x330A│
settimerminutes=    0x210C,//установка минут таймера                   │1│00001┃00│001│100┃0x210C│
settimerhours=      0x220C,//установка часов таймера                   │1│00010┃00│001│100┃0x220C│
settimer_on=        0x230C,//включение|выключение таймера              │1│x0011┃00│001│100┃0x230C│
settimer_off=       0x330C,//                                          │ │     ┃  │   │   ┃0x330C│
alarm=              0x0C49,//звучание будильника                       │0│01100┃01│001│001┃0x0C49│
alarmtimer=         0x0C8C,//Звучание таймера                          │0│01100┃10│001│100┃0x0C8C│
notalarm=           0x0CC9,//выключение звука будильника или таймера   │0│01100┃11│001│001┃0x0CC9│
//                                                                     └─┴─────┸──┴───┴───┸──────┘
			  } typemode;
			  
void setmode(typemode newmode);
void init_port_timer();
void init_port_input_sec();
void init_clock();
void save_alarm_to_eeprom();
void save_timer_to_eeprom();
void start_timer1();
void stop_timer1();
void change_minute(int8_t direct);
void change_hour(int8_t);
void change_alarm_minute(int8_t direct, int8_t changed_hour);
void change_alarm_hour(int8_t direct);
void change_alarm_on(int8_t direct);
void change_timer_minute(int8_t direct);
void change_timer_hour(int8_t direct);
void change_timer_on(int8_t direct);
void comp_time_alarm();


#endif /* CLOCK_H_ */
