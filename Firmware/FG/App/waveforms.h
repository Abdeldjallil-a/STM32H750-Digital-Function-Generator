/*
 * waveforms.h
 *
 *  Created on: May 7, 2026
 *      Author: DELL
 */

#ifndef WAVEFORMS_H_
#define WAVEFORMS_H_
#define LUT_SIZE 8192
#define DMA_buffer_SIZE 512

extern uint16_t DMA_buffer[DMA_buffer_SIZE];
extern uint16_t sine_wave[LUT_SIZE];
extern uint16_t square_wave[LUT_SIZE];
extern uint16_t triangle_wave[LUT_SIZE];
extern uint16_t dec_exponential[LUT_SIZE];
extern uint16_t current_wave[LUT_SIZE];

void generate_sine_wave(void);
void generate_square_wave(void);
void generate_triangle_wave(void);
void generate_dec_exponential_wave(void);
void select_waveform(void);


#endif /* WAVEFORMS_H_ */
