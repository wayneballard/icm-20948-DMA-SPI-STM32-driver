/*
 * icm20948.cpp
 *
 *  Created on: 2 груд. 2026 р.
 *      Author: ivan
 */

#include <spi.hpp>
#include <cmsis/stm32f411xe.h>
#include <icm20948.hpp>


namespace hal::icm20948{

	void select_bank(uint8_t bank){
		if(bank > 0x03U){
			return;
		}
		uint8_t value = (bank & 0x03U) << 4;
		hal::spi::write_register(REG_BANK_SEL, value);
	}

	namespace Bank_0{
		void heartbeat(){
			select_bank(0);
			hal::spi::read_register(WHO_AM_I);
		}

		void reset_DEVICE(){
			select_bank(0);
			uint8_t value = hal::spi::read_register(PWR_MGMT_1);
			value |= 0x80U;
			hal::spi::write_register(PWR_MGMT_1, value);
		}

		void SLEEP(){
			select_bank(0);
			uint8_t value = hal::spi::read_register(PWR_MGMT_1);
			value |= 0x40U;
			hal::spi::write_register(PWR_MGMT_1, value);
		}

		void wake_up(){
			select_bank(0);
			uint8_t value = hal::spi::read_register(PWR_MGMT_1);
			value &= ~0x40U;
			value &= ~0x20U;
			value = (value & ~0x07U) | 0x01U;
			hal::spi::write_register(PWR_MGMT_1, value);
		}

		void enable_LP(){
			select_bank(0);
			uint8_t value = hal::spi::read_register(PWR_MGMT_1);
			value |= 0x20U;
			hal::spi::write_register(PWR_MGMT_1, value);
		}

		void TEMP_DIS(){
			select_bank(0);
			uint8_t value = hal::spi::read_register(PWR_MGMT_1);
			value |= 0x10U;
			hal::spi::write_register(PWR_MGMT_1, value);
		}

		void enable_all_axes() {
			select_bank(0);
		    hal::spi::write_register(PWR_MGMT_2, 0x00);
		}


		int16_t read_sensor(uint8_t high_address, uint8_t low_address){
			uint8_t high_data = hal::spi::read_register(high_address);
			uint8_t low_data = hal::spi::read_register(low_address);
			uint16_t data_combined = ((static_cast<uint16_t>(high_data) << 8U) | low_data);

			return static_cast<int16_t>(data_combined);
		}
	}

	namespace Bank_2{
		void set_gyro_sample_rate(uint8_t divider){
			select_bank(2);
			hal::spi::write_register(GYRO_SMPLRT_DIV, divider);
		}

		void set_gyro_range(uint8_t range){
			if (range > 0x03U){
				return;
			}
			select_bank(2);
			uint8_t value = hal::spi::read_register(GYRO_CONFIG_1);
			value &= ~(0x03U << 1U);
			value |= (range & 0x03U) << 1U;
			hal::spi::write_register(GYRO_CONFIG_1, value);
		}

		void set_gyro_dlpf(uint8_t config){
			if(config > 0x07U){
				return;
			}
			select_bank(2);
			uint8_t value = hal::spi::read_register(GYRO_CONFIG_1);
			value &= ~(0x07U << 3U);
			value |= ((config & 0x07U) << 3U);
			value |= 0x01U;
			hal::spi::write_register(GYRO_CONFIG_1, value);
		}

		void set_accel_sample_rate(uint16_t divider){
			if(divider > 0x0FFFU){
				return;
			}
			select_bank(2);
			uint8_t upper = (divider >> 8U) & 0x0FU;
			uint8_t value = hal::spi::read_register(ACCEL_SMPLRT_DIV_1);
			uint8_t preserved_upper = (value & 0xF0U) | upper;
			uint8_t lower = divider & 0xFFU;
			hal::spi::write_register(ACCEL_SMPLRT_DIV_1, preserved_upper);
			hal::spi::write_register(ACCEL_SMPLRT_DIV_2, lower);
		}

		void set_accel_range(uint8_t range){
			if(range > 0x03U){
				return;
			}
			select_bank(2);
			uint8_t value = hal::spi::read_register(ACCEL_CONFIG_1);
			value &= ~(0x03U << 1);
			value |= (range & 0x03U) << 1;
			hal::spi::write_register(ACCEL_CONFIG_1, value);
		}

		void set_accel_dlpf(uint8_t config){
			if(config > 0x07U){
				return;
			}
			select_bank(2);
			uint8_t value = hal::spi::read_register(ACCEL_CONFIG_1);
			value &= ~(0x07U << 3U);
			value |= ((config & 0x07U) << 3U);
			value |= 0x01U;
			hal::spi::write_register(ACCEL_CONFIG_1, value);
		}
	}
}

