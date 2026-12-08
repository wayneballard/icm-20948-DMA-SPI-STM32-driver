/*
 * sysclock.hpp
 *
 *  Created on: 26 лист. 2026 р.
 *      Author: ivan
 */



#pragma once

#include <stdint.h>


namespace hal::clock{
	void init(uint32_t cpu_freq = 16000000U);
	[[nodiscard]] uint32_t millis();
}



