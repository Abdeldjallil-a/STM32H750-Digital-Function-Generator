/*
 * waveforms.c
 *
 *  Created on: May 7, 2026
 *      Author: DELL
 */

#include "main.h"
#include "waveforms.h"
#include "input.h"
#include <math.h>

#define LUT_SIZE 8192
#define DMA_buffer_SIZE 512
#define PI 3.14159265358979323846


uint16_t DMA_buffer[DMA_buffer_SIZE];
uint16_t sine_wave[LUT_SIZE];
uint16_t square_wave[LUT_SIZE];
uint16_t triangle_wave[LUT_SIZE];
uint16_t dec_exponential[LUT_SIZE];
uint16_t current_wave[LUT_SIZE];

uint8_t wave_index = 0;
uint16_t change_wave = GPIO_PIN_9;
typedef enum{
	sine, square, triangle, dec_expo
}Wave_form;


void generate_sine_wave(void){
	for(int i=0; i<LUT_SIZE;i++){
		sine_wave[i] = (2047*sin(2*PI*i/LUT_SIZE) + 2047);
	}
}
void generate_square_wave(void){
	for(int i=0; i<LUT_SIZE;i++){
		if(i < (LUT_SIZE/2)){
			square_wave[i] = 4095;
		}else{
			square_wave[i] = 0;
		}
	}
}
void generate_triangle_wave(void){
	for(int i=0; i<LUT_SIZE;i++){
		if(i < (LUT_SIZE/2)){
			triangle_wave[i] = (i * 4095 * 2) / (LUT_SIZE);
		}else{
			triangle_wave[i] = 4095 - ( (i - (LUT_SIZE/2)) * 4095 * 2) / (LUT_SIZE);
		}
	}
}

void generate_dec_exponential_wave(void){
	for(int i=0; i<LUT_SIZE;i++){
		dec_exponential[i] = 4095 * exp(-5.0 * i / LUT_SIZE);
	}
}



void select_waveform(void){
	if(button_pressed(change_wave)){
		wave_index = (wave_index + 1) % 4;

		switch (wave_index){
			case sine:
				for(int i=0; i<LUT_SIZE; i++){
					current_wave[i] = sine_wave[i];
				}
				break;
			case square:
				for(int i=0; i<LUT_SIZE; i++){
					current_wave[i] = square_wave[i];
				  }
				break;
			case triangle:
				for(int i=0; i<LUT_SIZE; i++){
					current_wave[i] = triangle_wave[i];
				  }
				break;
			case dec_expo:
				for(int i=0; i<LUT_SIZE; i++){
					current_wave[i] = dec_exponential[i];
				}
				break;
		}
	}
}


