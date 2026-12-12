/*
 * dma.cpp
 *
 *  Created on: 5 груд. 2026 р.
 *      Author: ivan
 */


#include <dma.hpp>
#include <cmsis/stm32f411xe.h>
#include <spi.hpp>
#include <sysclock.hpp>

namespace hal::dma{
    volatile bool rx_dma_complete = false;
    volatile bool tx_dma_complete = false;
	void enable_clock(){
		RCC->AHB1ENR |= RCC_AHB1ENR_DMA2EN;
	}

	void init_SPI1_stream(){
		DMA2_Stream0->CR &= ~DMA_SxCR_EN;
		DMA2_Stream3->CR &= ~DMA_SxCR_EN;
		while(DMA2_Stream0->CR & DMA_SxCR_EN) {};
		while(DMA2_Stream3->CR & DMA_SxCR_EN) {};

		DMA2_Stream0->CR &= ~DMA_SxCR_CHSEL_Msk;
		DMA2_Stream0->CR |= (3U << DMA_SxCR_CHSEL_Pos);
		DMA2_Stream0->CR &= ~DMA_SxCR_DIR_Msk;
		DMA2_Stream0->CR &= ~(DMA_SxCR_PSIZE_Msk | DMA_SxCR_MSIZE_Msk);
		DMA2_Stream0->CR |= (DMA_SxCR_MINC);
		DMA2_Stream0->CR &= ~(DMA_SxCR_PINC);
		DMA2_Stream0->CR &= ~(DMA_SxCR_PL_Msk);
		DMA2_Stream0->CR |= (1U << DMA_SxCR_PL_Pos);
		DMA2_Stream0->FCR &= ~(DMA_SxFCR_DMDIS);

		DMA2_Stream3->CR &= ~DMA_SxCR_CHSEL_Msk;
		DMA2_Stream3->CR |= (3U << DMA_SxCR_CHSEL_Pos);
		DMA2_Stream3->CR &= ~DMA_SxCR_DIR_Msk;
		DMA2_Stream3->CR |= (1U << DMA_SxCR_DIR_Pos);
		DMA2_Stream3->CR &= ~(DMA_SxCR_PSIZE_Msk | DMA_SxCR_MSIZE_Msk);
		DMA2_Stream3->CR |= (DMA_SxCR_MINC);
		DMA2_Stream3->CR &= ~(DMA_SxCR_PINC);
		DMA2_Stream3->CR &= ~(DMA_SxCR_PL_Msk);
		DMA2_Stream3->CR |= (1U << DMA_SxCR_PL_Pos);
		DMA2_Stream3->FCR &= ~(DMA_SxFCR_DMDIS);
	}

	DmaStatus SPI1_transfer(uint8_t address, uint8_t length, uint8_t* rx_buffer, uint8_t* tx_buffer, size_t rx_size, size_t tx_size){
		if(length == 0x0U || rx_buffer == nullptr || tx_buffer == nullptr || length > rx_size || length > tx_size){
			return DmaStatus::INVALID_ARGUMENT;
		}
		uint32_t error_flags =
		    DMA_LISR_TEIF0  |
		    DMA_LISR_DMEIF0 |
		    DMA_LISR_FEIF0  |
		    DMA_LISR_TEIF3  |
		    DMA_LISR_DMEIF3 |
		    DMA_LISR_FEIF3;

		SPI1->CR2 &= ~(SPI_CR2_RXDMAEN | SPI_CR2_TXDMAEN);

		DMA2_Stream0->CR &= ~DMA_SxCR_EN;
		DMA2_Stream3->CR &= ~DMA_SxCR_EN;


		uint32_t dma_start_time_1 = hal::clock::millis();
		while((DMA2_Stream0->CR & DMA_SxCR_EN) || (DMA2_Stream3->CR & DMA_SxCR_EN)){
	        if (hal::clock::millis() - dma_start_time_1 >= 5U)
	        {
	        	return handle_timeout();
	        }
		}
//		while (DMA2_Stream0->CR & DMA_SxCR_EN) {}
//		while (DMA2_Stream3->CR & DMA_SxCR_EN) {}

//		SPI1->CR2 &= ~(SPI_CR2_RXDMAEN | SPI_CR2_TXDMAEN);

		DMA2->LIFCR =
		    DMA_LIFCR_CFEIF0  |
		    DMA_LIFCR_CDMEIF0 |
		    DMA_LIFCR_CTEIF0  |
		    DMA_LIFCR_CHTIF0  |
		    DMA_LIFCR_CTCIF0  |
		    DMA_LIFCR_CFEIF3  |
		    DMA_LIFCR_CDMEIF3 |
		    DMA_LIFCR_CTEIF3  |
		    DMA_LIFCR_CHTIF3  |
		    DMA_LIFCR_CTCIF3;

		DMA2_Stream0->NDTR = length;
		DMA2_Stream3->NDTR = length;

		DMA2_Stream0->PAR = reinterpret_cast<uint32_t>(&SPI1->DR);
		DMA2_Stream3->PAR = reinterpret_cast<uint32_t>(&SPI1->DR);

		DMA2_Stream0->M0AR = reinterpret_cast<uint32_t>(rx_buffer);
		DMA2_Stream3->M0AR = reinterpret_cast<uint32_t>(tx_buffer);

		hal::spi::chip_select(true);

		(void)hal::spi::write(address | 0x80U);

	    DMA2_Stream0->CR |= DMA_SxCR_EN;
		DMA2_Stream3->CR |= DMA_SxCR_EN;
////
		DMA2_Stream0->CR |= DMA_SxCR_TCIE;
		NVIC_EnableIRQ(DMA2_Stream0_IRQn);
////

		SPI1->CR2 |= SPI_CR2_RXDMAEN | SPI_CR2_TXDMAEN;
		uint32_t start_time = hal::clock::millis();

		while(!rx_dma_complete || !tx_dma_complete){
			if(DMA2->LISR & error_flags)
			{
				if(!handle_EIF()){
					return DmaStatus::CLEANUP_FAILED;
				}
				return DmaStatus::TRANSFER_ERROR;
			}
//////
			uint32_t spi_sr_reg = SPI1->SR;

			bool overrun = (spi_sr_reg & SPI_SR_OVR) != 0U;
			bool mode_fault = (spi_sr_reg & SPI_SR_MODF) != 0U;

			if(overrun || mode_fault){
				if(!handle_EIF()){
					hal::spi::chip_select(false);
					return DmaStatus::CLEANUP_FAILED;
				}
				hal::spi::chip_select(false);

				if(overrun){
					(void)SPI1->DR;
					(void)SPI1->SR;
				}
				if(mode_fault){
					uint32_t spi_cr1 = SPI1->CR1;

					(void)SPI1->SR;

					spi_cr1 |= SPI_CR1_MSTR
							  |  SPI_CR1_SSM
							  |  SPI_CR1_SSI;

					spi_cr1 &= ~(SPI_CR1_SPE);

					SPI1->CR1 = spi_cr1;

					SPI1->CR1 |= SPI_CR1_SPE;

				}
				return DmaStatus::TRANSFER_ERROR;
			}

//////

			if ((DMA2->LISR & DMA_LISR_TCIF0) &&
				   (DMA2->LISR & DMA_LISR_TCIF3))
			{
				break;
			}
			if(hal::clock::millis() - start_time >= 5U){
				return handle_timeout();
			}
		}
		uint32_t spi_start_time = hal::clock::millis();
	    while (SPI1->SR & SPI_SR_BSY)
	    {
	        if (hal::clock::millis() - spi_start_time >= 5U)
	        {
	        	return handle_timeout();
	        }
	    }

	    SPI1->CR2 &= ~(SPI_CR2_RXDMAEN | SPI_CR2_TXDMAEN);
        //In normal DMA mode, reaching transfer completion
	    //automatically clears the stream's EN bit.

	    if ((DMA2_Stream0->CR & DMA_SxCR_EN) ||
	        (DMA2_Stream3->CR & DMA_SxCR_EN))
	    {
				if(!handle_EIF()){
					return DmaStatus::CLEANUP_FAILED;
				}
				return DmaStatus::TRANSFER_ERROR;
	    }

	    hal::spi::chip_select(false);

	    return DmaStatus::OK;
	}



	bool handle_EIF(){
		SPI1->CR2 &= ~(SPI_CR2_RXDMAEN | SPI_CR2_TXDMAEN);

	    DMA2_Stream0->CR &= ~(DMA_SxCR_EN);
		DMA2_Stream3->CR &= ~(DMA_SxCR_EN);

	    uint32_t start_time = hal::clock::millis();

	    while ((DMA2_Stream0->CR & DMA_SxCR_EN) ||
	           (DMA2_Stream3->CR & DMA_SxCR_EN))
	    {
	        if (hal::clock::millis() - start_time >= 5U)
	        {
	            hal::spi::chip_select(false);
	            return false;
	        }
	    }

		DMA2->LIFCR =
		    DMA_LIFCR_CFEIF0  |
		    DMA_LIFCR_CDMEIF0 |
		    DMA_LIFCR_CTEIF0  |
		    DMA_LIFCR_CHTIF0  |
		    DMA_LIFCR_CTCIF0  |
		    DMA_LIFCR_CFEIF3  |
		    DMA_LIFCR_CDMEIF3 |
		    DMA_LIFCR_CTEIF3  |
		    DMA_LIFCR_CHTIF3  |
		    DMA_LIFCR_CTCIF3;

		hal::spi::chip_select(false);

		return true;
	}

	DmaStatus handle_timeout(){
		if(!handle_EIF()){
			return DmaStatus::CLEANUP_FAILED;
		}
        return DmaStatus::TIMEOUT;
	}

	extern "C" void DMA2_Stream0_IRQHandler(void)
	{
	    if (DMA2->LISR & DMA_LISR_TCIF0)
	    {
	        DMA2->LIFCR = DMA_LIFCR_CTCIF0;

	        rx_dma_complete = true;
	    }
	}

	extern "C" void DMA2_Stream3_IRQHandler(void)
	{
	    if (DMA2->LISR & DMA_LISR_TCIF3)
	    {
	        DMA2->LIFCR = DMA_LIFCR_CTCIF3;

	        tx_dma_complete = true;
	    }
	}
}
