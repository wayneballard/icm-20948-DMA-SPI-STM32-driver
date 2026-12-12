/*
 * dma.hpp
 *
 *  Created on: 5 груд. 2026 р.
 *      Author: ivan
 */

#pragma once

#include <cstddef>
#include <cstdint>

namespace hal::dma{
	enum class DmaStatus : uint8_t{
		OK,
		INVALID_ARGUMENT,
		TRANSFER_ERROR,
		TIMEOUT,
		CLEANUP_FAILED
	};

	void enable_clock();
	void init_SPI1_stream();
	DmaStatus SPI1_transfer(uint8_t address, uint8_t length, uint8_t* rx_buffer, uint8_t* tx_buffer, size_t rx_size, size_t tx_size);
//	void SPI1_transfer(uint8_t address, uint8_t length, uint8_t* rx_buffer, uint8_t* tx_buffer);
	bool handle_EIF();
	extern "C" void DMA2_Stream0_IRQHandler();
	extern "C" void DMA2_Stream3_IRQHandler(void);
	DmaStatus handle_timeout();
}
