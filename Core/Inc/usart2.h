/*
 * usart2.h
 *
 *  Created on: 14-Dec-2026
 *      Author: SAKIB HOSSSAIN MOLLA
 */

#ifndef INC_USART2_H_
#define INC_USART2_H_


void usart2_write(uint8_t byte);

void usart2_print(const char *str);

int usart2_read(uint8_t *byte);


#endif /* INC_USART2_H_ */
