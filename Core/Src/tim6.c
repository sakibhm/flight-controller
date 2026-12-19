/*
 * tim6.c
 *
 *  Created on: 18-Dec-2026
 *      Author: SAKIB HOSSSAIN MOLLA
 */

//TIM6 is set to trigger every 1ms
#include "main.h"
#include "tim6.h"
#include "stm32f4xx.h"

void TIM6_start(){
	TIM6->PSC = 15;
	TIM6->ARR = 999;
	TIM6->CNT= 0;

	TIM6->EGR |= TIM_EGR_UG;
	TIM6->SR &= ~TIM_SR_UIF;

	TIM6->DIER |= TIM_DIER_UIE;

	TIM6->CR1 |= TIM_CR1_CEN;
}
