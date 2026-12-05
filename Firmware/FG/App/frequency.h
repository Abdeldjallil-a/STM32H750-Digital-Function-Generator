/*
 * frequency.h
 *
 *  Created on: May 7, 2026
 *      Author: DELL
 */

#ifndef FREQUENCY_H_
#define FREQUENCY_H_

extern uint32_t f_min;
extern uint32_t f_max;
extern uint32_t f_out;
extern uint32_t f_DAC;
extern uint32_t ADC_value;

typedef struct{
	uint32_t f_minimum;
	uint32_t f_maximum;
}Frequency_range;


void set_DAC_rate(uint32_t psc,uint32_t arr);
void select_frequency_range();
uint32_t calculate_output_frequency(uint32_t f_max, uint32_t f_min,uint32_t ADC_value);


#endif /* FREQUENCY_H_ */
