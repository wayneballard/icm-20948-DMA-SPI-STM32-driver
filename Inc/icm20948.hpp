/*
 * icm20948.hpp
 *
 *  Created on: 2 груд. 2026 р.
 *      Author: ivan
 */

#pragma once

#include <stdint.h>


namespace hal::icm20948{

	constexpr uint8_t REG_BANK_SEL = 0x7F;

	void select_bank(uint8_t number);

	namespace Bank_0{
		constexpr uint8_t WHO_AM_I = 0x00;
        constexpr uint8_t USER_CTRL = 0x03;
        constexpr uint8_t PWR_MGMT_1 = 0x06;
        constexpr uint8_t PWR_MGMT_2 = 0x07;

        // Accelerometer output registers
        constexpr uint8_t ACCEL_XOUT_H = 0x2D;
        constexpr uint8_t ACCEL_XOUT_L = 0x2E;
        constexpr uint8_t ACCEL_YOUT_H = 0x2F;
        constexpr uint8_t ACCEL_YOUT_L = 0x30;
        constexpr uint8_t ACCEL_ZOUT_H = 0x31;
        constexpr uint8_t ACCEL_ZOUT_L = 0x32;

        // Gyroscope output registers
        constexpr uint8_t GYRO_XOUT_H = 0x33;
        constexpr uint8_t GYRO_XOUT_L = 0x34;
        constexpr uint8_t GYRO_YOUT_H = 0x35;
        constexpr uint8_t GYRO_YOUT_L = 0x36;
        constexpr uint8_t GYRO_ZOUT_H = 0x37;
        constexpr uint8_t GYRO_ZOUT_L = 0x38;

    	void heartbeat();
    	void reset_DEVICE();
    	void SLEEP();
    	void wake_up();
    	void enable_LP();
    	void TEMP_DIS();
    	void enable_all_axes();
    	int16_t read_sensor(uint8_t high_address, uint8_t low_address);
	}

	namespace Bank_2{
		constexpr uint8_t GYRO_SMPLRT_DIV = 0x00;
		constexpr uint8_t GYRO_CONFIG_1 = 0x01;
		constexpr uint8_t GYRO_CONFIG_2 = 0x02;

		constexpr uint8_t ACCEL_SMPLRT_DIV_1 = 0x10;
		constexpr uint8_t ACCEL_SMPLRT_DIV_2 = 0x11;
		constexpr uint8_t ACCEL_CONFIG_1 = 0x14;
		constexpr uint8_t ACCEL_CONFIG_2 = 0x15;

		void set_gyro_sample_rate(uint8_t divider);
		void set_gyro_range(uint8_t range);
		void set_gyro_dlpf(uint8_t config);

		void set_accel_sample_rate(uint16_t divider);
		void set_accel_range(uint8_t range);
		void set_accel_dlpf(uint8_t config);
	}
}
