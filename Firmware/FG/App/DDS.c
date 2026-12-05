/*
 * DDS.c
 *
 *  Created on: May 7, 2026
 *      Author: DELL
 */

#include "main.h"
#include "DDS.h"
#include "waveforms.h"
#include "frequency.h"


uint32_t phase = 0;
uint32_t phase_step = 8589934;
uint32_t next_phase_step = 8589934;
uint16_t buffer_index = 0;


uint32_t calculate_phase_step(uint32_t f_out, uint32_t f_DAC){
	return (1ULL << 32) * f_out / f_DAC;
}

//*******************************************
void fill_buffer(uint16_t *buf,uint16_t end){
	for(int i=0; i < end; i++){
		buffer_index = (phase >> 19);
		buf[i] = current_wave[buffer_index];
		phase += phase_step;

	}
}


