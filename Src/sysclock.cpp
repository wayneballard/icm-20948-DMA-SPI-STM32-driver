/*
 * sysclock.cpp
 *
 *  Created on: 26 лист. 2026 р.
 *      Author: ivan
 */


#include <sysclock.hpp>
#include <cmsis/stm32f411xe.h>



namespace {
  volatile uint32_t counter_ms_ticks;
}

extern "C" void SysTick_Handler(){
	counter_ms_ticks += 1;
}

namespace hal::clock{
	void init(uint32_t cpu_freq){
		SysTick_Config(cpu_freq / 1000U);
	}

	uint32_t millis(){
		return counter_ms_ticks;
	}

}



