/*
 * DDS.h
 *
 *  Created on: May 7, 2026
 *      Author: DELL
 */

#ifndef DDS_H_
#define DDS_H_

extern uint32_t phase;
extern uint32_t  phase_step;
extern uint32_t  next_phase_step;
extern uint16_t buffer_index;

uint32_t calculate_phase_step(uint32_t f_out,uint32_t f_DAC);
void fill_buffer(uint16_t *buf,uint16_t end);


#endif /* DDS_H_ */
