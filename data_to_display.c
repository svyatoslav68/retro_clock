#include <avr/io.h>
#include <avr/eeprom.h>
#include <stddef.h>
#include "RTOS.h"
#include "button.h"
#include "encoder.h"
#include "clock.h"
#include "out_to_serial.h"
#include "data_to_display.h"

volatile uint8_t data_for_display[LENGTH_ARRAY] = {1,45,0};
extern int8_t clock_array[LENGTH_ARRAY];
extern int8_t alarm_array[LENGTH_ARRAY];
extern int8_t timer_array[LENGTH_ARRAY];
extern const typemode  mode;
extern const uint8_t number_flash_digit;

uint8_t mask_digits = 0x00; // Маска, биты соответстующие отображаемым разрядам равны "1"
volatile uint8_t flash_digit = 0;

volatile uint8_t displayed_dot = 0;      // Установленный в "1" младший бит(0-вой), показывает, что светится нижняя точка
                                         // Установленный в "1" 1-й бит, показывает что светится верхняя точка
extern uint8_t digits[];
#if defined(DISPLAY_LED_7SEG)
/* На семисегментном индикаторе для отображения часов или минут требуется
 * одно однобайтное число, поэтому используется int8_t. */
int8_t displayed_number = 0x00;
#elif defined(DISPLAY_IN12)
/* Числа на индикаторах отображаются с помощью дешифраторов, поэтому для 
 * отображения двухразрядного числа требуется два байта. Дешифратор получает 
 * числа в двоично-десятичном коде. Поэтому используется тип uint16_t. */
uint16_t displayed_number = 0x0000;
#endif

#if defined(DISPLAY_LED_7SEG)
void init_display(void) {
	/* Функция инициализирует порт, отвественный за управление миганием 
	 * разрядов часов и минут. Кроме того, функция инициализирует "1" глобальную 
	 * переменную, которая показывает, какие разряды горят, а какие нет. 
	 * Глобальная переменная mask_digits предназначена для восстановления инициализации. */
	DIRECT_DISPLAY = 0xFF;
	for (int i = 0; i < NUMBER_DIGIT; ++i){
		//mask_digits |= (1 << i);
		mask_digits = mask_digits | (1 << (i + PORT_DIGIT_0));
	}
	flash_digit = mask_digits;
	DIRECT_DIGITS = mask_digits;
}	

#elif defined(DISPLAY_IN12)
int8_t word_dec_to_bindec(uint16_t decimal_number, uint16_t *result){
	/*Функция преобразования десятичного числа в двоично-десятичное.
	 * Результат преобразования в параметре типа указатель. Возвращает
	 * -1, если число не попадает в диапазон [0, 9999], 1 - если 
	 *  преобразование успешно */
		if ((decimal_number > 9999) || (decimal_number < 0))
			return -1;
		else {
			*result = 0;
			for(uint8_t i = 0; i < 2*NUMBER_BYTE_SERIAL_REGISTER; ++i){
				uint16_t half_byte = (decimal_number%10) << 4*i;
				decimal_number /=10;
				*result |= half_byte;
			}
			return 1;
		}
}

int8_t byte_dec_to_bindec(uint8_t decimal_number, uint8_t *result){
	/*Функция преобразования десятичного числа в двоично-десятичное.
	 * Результат преобразования в параметре типа указатель. Возвращает
	 * -1, если число не попадает в диапазон [0, 99], 1 - если 
	 *  преобразование успешно */
		if ((decimal_number > 99) || (decimal_number < 0))
			return -1;
		else {
			*result = 0;
			for(uint8_t i = 0; i < 2*NUMBER_BYTE_SERIAL_REGISTER; ++i){
				uint8_t half_byte = (decimal_number%10) << 4*i;
				decimal_number /=10;
				*result |= half_byte;
			}
			return 1;
		}
}

void init_blinking(){
	/* Инициализация порта, ответственного за управление миганием разрядов и 
	 * ламп-разделителей часов и минут. */
	DIRECT_BLINKING |= (1 << BLINK_DIGIT_HOURS) | (1 << BLINK_DIGIT_MINUTES) |\
		(1 << BLINK_LAMP_TOP) | (1 << BLINK_LAMP_BOTTOM);
} 
#endif

void display_array(void){
	displayed_number = 0;
	
#if defined(DISPLAY_LED_7SEG)
	static uint8_t number_digit = 0; // Номер отображаемого разряда
	uint8_t byte_data = 0x00;
#elif defined(DISPLAY_IN12)
	uint8_t bindec_value = 0x00;
#endif
	//PORT_TEST |= (1 << ONE_PIN_TEST3);
    if (mode & (1 << VIEW_CLOCK_BIT)) {
#if defined(DISPLAY_LED_7SEG)
		displayed_number = *(clock_array + ((LENGTH_ARRAY - 1) - number_digit/DIGIT_FOR_NUMBER - 1));
#elif defined(DISPLAY_IN12)
		if (byte_dec_to_bindec(*clock_array, &bindec_value) > -1){
			displayed_number = bindec_value;
			displayed_number <<= 8;
		}
		if (byte_dec_to_bindec(*(clock_array + 1), &bindec_value) > -1){
			displayed_number |= bindec_value;	 
		}
#endif
    }
    else {
        if (mode & (1 << VIEW_ALARM_BIT)){
#if defined(DISPLAY_LED_7SEG)
            displayed_number = *(alarm_array + ((LENGTH_ARRAY - 1) - number_digit/DIGIT_FOR_NUMBER - 1));
#elif defined(DISPLAY_IN12)
            if (byte_dec_to_bindec(*alarm_array , &bindec_value) > -1){
                displayed_number = bindec_value;
                displayed_number <<= 8;
            }
            if (byte_dec_to_bindec(*(alarm_array  + 1), &bindec_value) > -1){
                displayed_number |= bindec_value;	 
            }
#endif
        }
        else {
            if (mode & (1 << VIEW_TIMER_BIT)){
#if defined(DISPLAY_LED_7SEG)
                displayed_number = *(timer_array + ((LENGTH_ARRAY - 1) - number_digit/DIGIT_FOR_NUMBER - 1));
#elif defined(DISPLAY_IN12)
            if (byte_dec_to_bindec(*timer_array, &bindec_value) > -1){
                displayed_number = bindec_value;
                displayed_number <<= 8;
            }
            if (byte_dec_to_bindec(*(timer_array + 1), &bindec_value) > -1){
                displayed_number |= bindec_value;	 
            }
#endif
            }
        }
	}
#if defined(DISPLAY_LED_7SEG)
	/* Для семисегментного индикатора нужно сначала считать из ПЗУ байт, соответствующий 
	 * отображаемой цифре. */
	if (DIGIT_FOR_NUMBER > 1) {
		byte_data = eeprom_read_byte(digits + ((number_digit%2)?displayed_number/10:displayed_number%10)); // Считываем из ПЗУ байт соответсвующий цифре
	}
	else {
		byte_data = eeprom_read_byte(digits + displayed_number);
	}
	/* для осуществления мигания точек нужно во время, когда переменная displayed_dot установлена, 
	* добавить включение сегмента, определенного константой IND_DOT */
	switch (number_digit){
		case 2:
		case 3:
			/* В старших разрядах нет точки, поэтому из записываем без изменения */
			PORT_DISPLAY = byte_data;
			break;
		case 0:
            if (mode & (1 << FLASH_BOTTOM_LAMP_BIT)) {
#ifdef COMMON_CATOD
				PORT_DISPLAY = (displayed_dot & 0x01)?(byte_data | IND_DOT):byte_data;
#endif /* COMMON_CATOD */
#ifdef COMMON_ANOD
				PORT_DISPLAY = (displayed_dot & 0x01)?(byte_data & IND_DOT):byte_data;
#endif /* COMMON_ANOD */
			}
			else {
#ifdef COMMON_CATOD
				PORT_DISPLAY = byte_data | IND_DOT;
#endif /* COMMON_CATOD */
#ifdef COMMON_ANOD
				//PORT_DISPLAY = byte_data & IND_DOT;
				PORT_DISPLAY = (displayed_dot & 0x01)?(byte_data & IND_DOT):byte_data;
#endif /* COMMON_ANOD */
			}
			break;
		case 1:
            if (mode & (1 << FLASH_TOP_LAMP_BIT)) {
#ifdef COMMON_CATOD
		 PORT_DISPLAY = (displayed_dot & 0x02)?(byte_data | IND_DOT):byte_data;
#endif /* COMMON_CATOD */
#ifdef COMMON_ANOD
		 PORT_DISPLAY = (displayed_dot & 0x02)?(byte_data & IND_DOT):byte_data;
#endif /* COMMON_ANOD */
			}
			else {
#ifdef COMMON_CATOD
				PORT_DISPLAY = byte_data | IND_DOT;
#endif /* COMMON_CATOD */
#ifdef COMMON_ANOD
				//PORT_DISPLAY = byte_data & IND_DOT;
				PORT_DISPLAY = (displayed_dot & 0x02)?(byte_data & IND_DOT):byte_data;
#endif /* COMMON_ANOD */
			}
		 break;
		default:
			;
	}
	PORT_DIGITS &= ~mask_digits;
	PORT_DIGITS |= ((1 << (number_digit + PORT_DIGIT_0)) & flash_digit);	
	if (++number_digit == NUMBER_DIGIT)
		number_digit = 0; 
#elif defined(DISPLAY_IN12)
	output_word(displayed_number);
	if (!(ACSR & (1 << AC0))) {
		/* Если на инвертирующем входе компаратора напряжение больше опорного, 
			то еще раз выводим данные на индикатор */
		output_word(0x0000);
		output_word(displayed_number);
	}
	//blinking_lamps();
#endif //DISPLAY_LED_7SEG
	//PORT_TEST &= ~(1 << ONE_PIN_TEST3);
}  // function display_array()

void blinking_lamps(void){
/* В режиме газоразрядного индикатора мигание ламп осуществляется вызовом этой
 * функции из диспетчера задач.
 * В функции выводы портов, к которым подключены лампы меняют свое состояние 
 * на противоположное. */
#if defined(DISPLAY_IN12)
    PORT_BLINKING = (((mode & (1 << FLASH_TOP_LAMP_BIT))) || (((mode == setalarm_on) && (*(alarm_array + 2))) || ((mode == settimer_on) && (*(timer_array +2)))))?
	    PORT_BLINKING ^ (1 << BLINK_LAMP_TOP):PORT_BLINKING | (1 << BLINK_LAMP_TOP);
#endif
		if (mode & (1 << FLASH_TOP_LAMP_BIT)) {
			displayed_dot = displayed_dot ^ 0x02; 
		}
		else {  switch (mode) {
					case setalarm_on:
						displayed_dot = (*(alarm_array + 2))? displayed_dot | 0x02: displayed_dot & ~0x02;
						break;
					case settimer_on:
						displayed_dot = (*(timer_array + 2))? displayed_dot | 0x02: displayed_dot & ~0x02;
						break;	
					default:
						displayed_dot = displayed_dot | 0x02;	
				}
		}
#if defined(DISPLAY_IN12)	
	PORT_BLINKING = (((mode & (1 << FLASH_BOTTOM_LAMP_BIT))) || (((mode == setalarm_on) && (*(alarm_array + 2))) || ((mode == settimer_on) && (*(timer_array +2)))))?		
		PORT_BLINKING ^ (1 << BLINK_LAMP_BOTTOM):PORT_BLINKING | (1 << BLINK_LAMP_BOTTOM);
#endif		
		if (mode & (1 << FLASH_BOTTOM_LAMP_BIT)) {
			displayed_dot = displayed_dot ^ 0x01;
		}
		else {
			switch (mode) {
				case setalarm_on:
					displayed_dot = (*(alarm_array + 2))? displayed_dot | 0x01: displayed_dot & ~0x01;
					break;
				case settimer_on:
					displayed_dot = (*(timer_array + 2))? displayed_dot | 0x01: displayed_dot & ~0x01;
					break;
				default:
					displayed_dot = displayed_dot | 0x01;
			}
		}
}

void blinking_digits(void){
    /* Функция периодически вызывается из диспетчера задач.
     * Газоразрядные индикаторы мигают, когда установлен соответствующий 
     * (FLASH_DIGIT_MINUTES_BIT или FLASH_DIGIT_HOURS_BIT) бит 
     * глобальной переменной mode. 
     * Мигание осуществляется переключением соответствующего разряда порта
     * PORT_BLINKING. Если соответствующие биты не установлены, то разряд
     * порта включается в "1". То есть индикаторы светятся. */
#if defined(DISPLAY_IN12)
    PORT_BLINKING = (mode & (1 << FLASH_DIGIT_HOURS_BIT))?\
        PORT_BLINKING ^ (1 << BLINK_DIGIT_HOURS):PORT_BLINKING | (1 << BLINK_DIGIT_HOURS);
    PORT_BLINKING = (mode & (1 << FLASH_DIGIT_MINUTES_BIT))?\
        PORT_BLINKING ^ (1 << BLINK_DIGIT_MINUTES):PORT_BLINKING | (1 << BLINK_DIGIT_MINUTES);
#elif defined(DISPLAY_LED_7SEG)
	if (!number_flash_digit){
		/* Если не мигаем, то глобальной переменной flash_digit присваиваем все "1"
		 * разрядам, соответствующим цифрам индикатора */
		init_display();
	}
	else {
		if (flash_digit == mask_digits) {
			flash_digit ^= (number_flash_digit << PORT_DIGIT_0);
		}
		else {
			flash_digit = mask_digits;
		}
	}
#endif // DISPLAY_IN12
}


