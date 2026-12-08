/*
 * i2c.hpp
 *
 *  Created on: 29 лист. 2026 р.
 *      Author: ivan
 */

#pragma once

#include <stdint.h>

namespace hal::i2c{
	void enable_clocks();
	void configure_i2c();
	void write(uint8_t address, uint8_t data);
	[[nodiscard]] uint8_t read(uint8_t address);
}

