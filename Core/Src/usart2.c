/*
 * usart2.c
 *
 *  Created on: 14-Dec-2026
 *      Author: SAKIB HOSSSAIN MOLLA
 */

#include "stm32f4xx.h"
#include <stdint.h>
#include "usart2.h"
#include "main.h"


void usart2_write(uint8_t byte){

	while(!(USART2->SR & USART_SR_TXE));

	USART2->DR = byte;

}

void usart2_print(const char *str){

	while(*str){

		usart2_write((uint8_t)(*str++));

	}

	while(!(USART2->SR & USART_SR_TC));
}

int usart2_read(uint8_t *byte){
	if (USART2->SR & USART_SR_RXNE){
		*byte = (uint8_t)(USART2->DR & 0XFFU);
		return 1;
	}else{
		return 0;
	}
}
