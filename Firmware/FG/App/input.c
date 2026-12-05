/*
 * input.c
 *
 *  Created on: May 7, 2026
 *      Author: DELL
 */

#include "input.h"
#include "main.h"
#include <stdint.h>


uint8_t button_pressed(uint16_t pin_nbr){
	if(HAL_GPIO_ReadPin(GPIOA, pin_nbr)  == GPIO_PIN_RESET){
		HAL_Delay(20);
		if(HAL_GPIO_ReadPin(GPIOA, pin_nbr)  == GPIO_PIN_RESET){
			while(HAL_GPIO_ReadPin(GPIOA, pin_nbr) == GPIO_PIN_RESET){
			}
			return 1;
		}
	}
	return 0;
}

