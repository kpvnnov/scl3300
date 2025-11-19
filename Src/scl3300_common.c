/*
 * Library Name: 	SCL3300 (SPI) - STM32 HAL and SCL3300 API Based Library
 * Written By:		Peter Kostenko
 * Date Written:	19-11-2025 (DD-MM-YYYY)
 * Last Modified:	19-11-2025 (DD-MM-YYYY)
 * Description:		This library measures with SCL3300 (SPI) 3-axis MEMS sensor based on STM32 HAL
 * 					and SCL3300 API. 
 * References:
 * 	- https://www.murata.com/-/media/webrenewal/products/sensor/pdf/datasheet/datasheet_scl3300-d01.ashx [Datasheet]
 *
 * Copyright (C) 2025 - Peter Kostenko
 *
	This software library is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    This software library is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program.  If not, see <https://www.gnu.org/licenses/>.
 *
 *  */

/* Necessary functions for SCL3300 API are defined here. (Functions that are hardware dependent.) */

#include "scl3300_common.h"

// SPI handler
SPI_HandleTypeDef scl3300_SPI_Handler; // SPI peripheral for the device.


// SCL3300 Variables
struct scl3300_dev scl;
struct scl3300_data * SCL3300_DATA;
int8_t rslt;
struct scl3300_conf conf;


/* Complete init. function. */
int8_t scl3300_start(struct scl3300_data *dataPtr, SPI_HandleTypeDef *handler) {

	// SPI handler copy
	memcpy(&scl3300_SPI_Handler, handler, sizeof(*handler));

	// Init.
	scl3300_interface_init(&scl, SCL3300_SPI_INTF);
	scl3300_init(&scl);

	// Init. for data variable
	SCL3300_DATA = dataPtr;


	return rslt;
}

/* Force mode measurement. */
int8_t bme68x_single_measure(struct bme68x_data *dataPtr) {

	bme68x_set_op_mode(BME68X_FORCED_MODE, &bme);

	/* Calculate delay period in microseconds */
	del_period = bme68x_get_meas_dur(BME68X_FORCED_MODE, &conf, &bme)
			+ (heatr_conf.heatr_dur * 1000);
	bme.delay_us(del_period, bme.intf_ptr);

	/* Check if rslt == BME68X_OK, report or handle if otherwise */
	rslt = bme68x_get_data(BME68X_FORCED_MODE, dataPtr, &n_fields, &bme);

	return rslt;
}

/* Necessary functions. */
// I2C write function.
BME68X_INTF_RET_TYPE bme68x_i2c_write(uint8_t reg_addr, const uint8_t *reg_data,
		uint32_t len, void *intf_ptr) {
	uint8_t dev_addr = *(uint8_t*) intf_ptr;

	if (HAL_I2C_Mem_Write(&BME68x_I2C_Handler, (uint16_t) (dev_addr << 1), reg_addr, 1,
			(uint8_t*) reg_data, len, 15) == HAL_OK)
		return 0;

	return 1;
}

// I2C read function.
BME68X_INTF_RET_TYPE bme68x_i2c_read(uint8_t reg_addr, uint8_t *reg_data,
		uint32_t len, void *intf_ptr) {
	uint8_t dev_addr = *(uint8_t*) intf_ptr;

	if (HAL_I2C_Mem_Read(&BME68x_I2C_Handler, (uint16_t) ((dev_addr << 1) | 0x1), reg_addr,
			1, reg_data, len, 15) == HAL_OK)
		return 0;

	return 1;
}

// BME68x delay function
void bme68x_delay_us(uint32_t period, void *intf_ptr) {
	HAL_Delay(period / 1000);
}

// scl3300 interface function
int8_t scl3300_interface_init(struct scl3300_dev *scl, uint8_t intf) {
	int8_t rslt = SCL3300_OK;

	if (scl != NULL) {

		// Check for the device on the SPI line
		if (здесь надо вызвать какой-то id	== HAL_OK) {
			// Device found at the SPI interface.
			rslt = 0;
		} else {
			rslt = -2; // Communication error.
			return rslt;
		}

		/* Bus configuration : SPI */
		if (intf == SCL3300_SPI_INTF) {
			bme->read = scl3300_spi_read;
			bme->write = scl3300_spi_write;
			bme->intf = SCL3300_SPI_INTF_INTF;
		} else {
			return -2;
		}

		bme->delay_us = scl3300_delay_us;
		bme->intf_ptr = &dev_addr;
	} else {
		rslt = SCL3300_E_NULL_PTR;
	}

	return rslt;
}

