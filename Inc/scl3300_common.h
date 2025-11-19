/**
 * Copyright (C) 2025 Peter Kostenko. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifdef __cplusplus
extern "C" {
#endif /*__cplusplus */

#include "scl3300.h"

/*!
 *  @brief Function to select the interface SPI.
 *
 *  @param[in] scl      : Structure instance of scl_dev
 *  @param[in] intf     : Interface selection parameter
 *
 *  @return Status of execution
 *  @retval 0 -> Success
 *  @retval < 0 -> Failure Info
 */
int8_t scl3300_interface_init(struct scl3300_dev *scl, uint8_t intf);
