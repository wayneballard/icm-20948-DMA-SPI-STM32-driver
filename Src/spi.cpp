/*
 * i2c.cpp
 *
 *  Created on: 27 лист. 2026 р.
 *      Author: ivan
 */



#include <cmsis/stm32f411xe.h>
#include <spi.hpp>


namespace hal::spi{
	void enable_clocks(){
		RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
		RCC->APB2ENR |= RCC_APB2ENR_SPI1EN;

		(void)RCC->AHB1ENR;
	}

	void configure_spi(){
		//alternate function mode for PA5, PA6, PA7
		GPIOA->MODER &= ~((3U << 10U) | (3U << 12U) | (3U << 14U));
		GPIOA->MODER |= ((2U << 10U) | (2U << 12U) | (2U << 14U));

		//PA4 set as GPIO
		GPIOA->MODER &= ~(3U << 8U);
		GPIOA->MODER |= (1U << 8U);

		//PA4: device deselected(HIGH)
		GPIOA->BSRR = (1U << 4U);

		//Connect to SPI1 peripheral
		GPIOA->AFR[0] &= ~((0xFU << 20U) | (0xFU << 24U) | (0xFU << 28U));
		GPIOA->AFR[0] |= ((0x5U << 20U) | (0x5U << 24U) | (0x5U << 28U));

		//Enable SPI Control Register
		SPI1->CR1 |= SPI_CR1_MSTR;

		//CS control(software management, HIGH state are enabled)
		SPI1->CR1 |= SPI_CR1_SSM;
		SPI1->CR1 |= SPI_CR1_SSI;

		//Prescaler: divide by 16
		SPI1->CR1 &= ~(7U << 3U);
		SPI1->CR1 |= (3U << 3U);

		//Clock polarity
		SPI1->CR1 &= ~(SPI_CR1_CPOL | SPI_CR1_CPHA);

		//8-bit data frame
		SPI1->CR1 &= ~SPI_CR1_DFF;

		//enable SPI inside CR
		SPI1->CR1 |= SPI_CR1_SPE;
	}


	void chip_select(bool active){
		if(active){
			GPIOA->BSRR = (1U << (4U + 16U));
		}
		else{
			GPIOA->BSRR = (1U << 4U);
		}
	}

	uint8_t write(uint8_t data){
		// Wait until transmit buffer is empty
		while (!(SPI1->SR & SPI_SR_TXE));

		// Send one byte
		*reinterpret_cast<volatile uint8_t*>(&SPI1->DR) = data;

		// Wait until reception is complete
		while (!(SPI1->SR & SPI_SR_RXNE));

		uint8_t result = *reinterpret_cast<volatile uint8_t*>(&SPI1->DR);

		return result;

	}

	uint8_t read_register(uint8_t address){
		chip_select(true);
		write(address | 0x80);
		uint8_t result = hal::spi::write(0x00);
		while (SPI1->SR & SPI_SR_BSY);
		chip_select(false);
		return result;
	}

	void write_register(uint8_t address, uint8_t value){
		chip_select(true);
		write(address);
		write(value);
		while (SPI1->SR & SPI_SR_BSY);
		chip_select(false);

	}

	template <size_t N>
	int16_t burst_read(uint8_t first_address, uint8_t(&buffer)[N]){
		chip_select(true);
		write(first_address | 0x80U);
		for(size_t i = 0; i < N; i++){
			buffer[i] = write(0x00U);
		}
		while (SPI1->SR & SPI_SR_BSY);
		chip_select(false);
	}
}
