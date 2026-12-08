/*
 * test.h
 *
 * Created: 14.07.2026 20:32:19
 *  Author: Svyatoslav
 * Заголовочный файл, содержит маросы для тестовых выходов
 */ 


#ifndef TEST_H_
#define TEST_H_


#if defined(__AVR_ATmega16A__) 
#define DDR_TEST DDRD
#define PORT_TEST PORTD

/* Пины для отладки */
#define ONE_PIN_TEST1 PORTD4  /* Таймер от менеджера задач таймера */
#define ONE_PIN_TEST2 PORTD5  /* Изменение положения энкодера */
#define ONE_PIN_TEST3 PORTD6  /* Изменение значений энкодером */
#define ONE_PIN_TEST4 PORTD7  /* reading_encoder() */
#endif
#if defined(__AVR_ATmega8A__)
#define DDR_TEST DDRC
#define PORT_TEST PORTC
#define ONE_PIN_TEST1 PORTC0 
#define ONE_PIN_TEST2 PORTC1 
#define ONE_PIN_TEST3 PORTC2 
#define ONE_PIN_TEST4 PORTC3 
#endif




#endif /* TEST_H_ */
