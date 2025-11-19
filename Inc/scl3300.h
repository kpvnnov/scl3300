/**
* Copyright (c) 2025 Peter Kostenko. All rights reserved.
*
* BSD-3-Clause
*
* Redistribution and use in source and binary forms, with or without
* modification, are permitted provided that the following conditions are met:
*
* 1. Redistributions of source code must retain the above copyright
*    notice, this list of conditions and the following disclaimer.
*
* 2. Redistributions in binary form must reproduce the above copyright
*    notice, this list of conditions and the following disclaimer in the
*    documentation and/or other materials provided with the distribution.
*
* 3. Neither the name of the copyright holder nor the names of its
*    contributors may be used to endorse or promote products derived from
*    this software without specific prior written permission.
*
* THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
* "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
* LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS
* FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE
* COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT,
* INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
* (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
* SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
* HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT,
* STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING
* IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
* POSSIBILITY OF SUCH DAMAGE.
*
* @file       scl3300.h
* @date       2025-11-19
* @version    v1.0.1
*
*/

/*!
 * @defgroup scl3300
 * @brief <a href="https://www.murata.com/products/sensor/inclinometer/overview/lineup/scl3300">Product Overview</a>
 * and  <a href="https://www.murata.com/-/media/webrenewal/products/sensor/pdf/datasheet/datasheet_scl3300-d01.ashx">datasheet</a>
 */

#ifndef __SCL_3300_H_
#define __SCL_3300_H_

#include "scl3300_defs.h"

/* CPP guard */
#ifdef __cplusplus
extern "C" {
#endif

/**
 * \ingroup scl3300
 * \defgroup scl3300ApiInit Initialization
 * @brief Initialize the sensor and device structure
 */

/*!
 * \ingroup scl3300ApiInit
 * \page scl3300_api_scl3300_init scl3300_init
 * \code
 * int8_t scl3300_init(struct scl3300_dev *dev);
 * \endcode
 * @details This API reads the chip-id of the sensor which is the first step to
 * verify the sensor and also calibrates the sensor
 * As this API is the entry point, call this API before using other APIs.
 *
 * @param[in,out] dev : Structure instance of scl3300_dev
 *
 * @return Result of API execution status
 * @retval 0 -> Success
 * @retval < 0 -> Fail
 */
int8_t scl3300_init(struct scl3300_dev *dev);

/**
 * \ingroup scl3300
 * \defgroup scl3300ApiRegister Registers
 * @brief Generic API for accessing sensor registers
 */

/*!
 * \ingroup scl3300ApiRegister
 * \page scl3300_api_scl3300_set_regs scl3300_set_regs
 * \code
 * int8_t scl3300_set_regs(const uint8_t reg_addr, const uint8_t *reg_data, uint32_t len, struct scl3300_dev *dev)
 * \endcode
 * @details This API writes the given data to the register address of the sensor
 *
 * @param[in] reg_addr : Register addresses to where the data is to be written
 * @param[in] reg_data : Pointer to data buffer which is to be written
 *                       in the reg_addr of sensor.
 * @param[in] len      : No of bytes of data to write
 * @param[in,out] dev  : Structure instance of bme68x_dev
 *
 * @return Result of API execution status
 * @retval 0 -> Success
 * @retval < 0 -> Fail
 */
int8_t scl3300_set_regs(const uint8_t *reg_addr, const uint8_t *reg_data, uint32_t len, struct scl3300_dev *dev);


#ifdef __cplusplus
}
#endif /* End of CPP guard */
#endif /* __SCL_3300_H_ */
