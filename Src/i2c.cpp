/*
 * i2c.cpp
 *
 *  Created on: 29 лист. 2026 р.
 *      Author: ivan
 */

#include <cmsis/stm32f411xe.h>

namespace hal::i2c{
	void enable_clocks(){
		RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;
		RCC->APB1ENR |= RCC_APB1ENR_I2C1EN;

		(void)RCC->AHB1ENR;
	}

}


