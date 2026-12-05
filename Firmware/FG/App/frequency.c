/*
 * frequency.c
 *
 *  Created on: May 7, 2026
 *      Author: DELL
 */

#include "main.h"
#include "frequency.h"
#include "input.h"


uint32_t f_min;
uint32_t f_max;
uint32_t f_out;
uint32_t f_DAC;
uint32_t ADC_value;

uint16_t f_10Hz = GPIO_PIN_0;
uint16_t f_100Hz = GPIO_PIN_1;
uint16_t f_1kHz = GPIO_PIN_2;
uint16_t f_10kHz = GPIO_PIN_3;


Frequency_range ranges[4] = {
		{10,100},{100,1000},{1000,10000},{10000,50000}
};


void set_DAC_rate(uint32_t psc,uint32_t arr){

    __HAL_TIM_SET_PRESCALER(&htim6, psc);
    __HAL_TIM_SET_AUTORELOAD(&htim6, arr);

    htim6.Instance->EGR = TIM_EGR_UG;
}


void select_frequency_range(){
	if(button_pressed(f_10Hz)){
		f_min = ranges[0].f_minimum;
		f_max = ranges[0].f_maximum;
		set_DAC_rate(49,49);
		f_DAC = 80000;
	}else if(button_pressed(f_100Hz)){
		f_min = ranges[1].f_minimum;
		f_max = ranges[1].f_maximum;
		set_DAC_rate(9,24);
		f_DAC = 800000;
	}else if(button_pressed(f_1kHz)){
		f_min = ranges[2].f_minimum;
		f_max = ranges[2].f_maximum;
		set_DAC_rate(9,19);
		f_DAC = 1000000;
	}else if(button_pressed(f_10kHz)){
		f_min = ranges[3].f_minimum;
		f_max = ranges[3].f_maximum;
		set_DAC_rate(9,19);
		f_DAC = 1000000;
	}
}


uint32_t calculate_output_frequency(uint32_t f_max, uint32_t f_min,uint32_t ADC_value){
	return f_min + ((f_max - f_min) * ADC_value) / 4095;
}


