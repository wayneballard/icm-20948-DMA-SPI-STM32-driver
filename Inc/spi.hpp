/*
 * i2c.hpp
 *
 *  Created on: 27 лист. 2026 р.
 *      Author: ivan
 */

#pragma once

#include <stdint.h>
#include <cstdint>
#include <cstddef>
#include <cstdio>

namespace hal::spi{
	void enable_clocks();
	void configure_spi();
	[[nodiscard]] uint8_t write(uint8_t data);
	void write_register(uint8_t address, uint8_t data);
	[[nodiscard]] uint8_t read_register(uint8_t address);
	void chip_select(bool active);

	template <size_t N>
	int16_t burst_read(uint8_t first_address, uint8_t(&buffer)[N]);
}






