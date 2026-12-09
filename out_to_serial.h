/*
 * out_to_serial.h
 *
 * Created: 19.07.2026 17:38:21
 *  Author: Святослав
 */ 


#ifndef OUT_TO_SERIAL_H_
#define OUT_TO_SERIAL_H_

#define NUMBER_BYTE_SERIAL_REGISTER 2

void init_serial_port();
void output_byte(const uint8_t byte);
void output_word(const uint16_t word);

#endif /* OUT_TO_SERIAL_H_ */