/*
 * Copyright (c) 2018, The Linux Foundation. All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are
 * met:
 *     * Redistributions of source code must retain the above copyright
 *       notice, this list of conditions and the following disclaimer.
 *     * Redistributions in binary form must reproduce the above
 *       copyright notice, this list of conditions and the following
 *       disclaimer in the documentation and/or other materials provided
 *       with the distribution.
 *     * Neither the name of The Linux Foundation nor the names of its
 *       contributors may be used to endorse or promote products derived
 *       from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED "AS IS" AND ANY EXPRESS OR IMPLIED
 * WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF
 * MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NON-INFRINGEMENT
 * ARE DISCLAIMED.  IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS
 * BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR
 * BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE
 * OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN
 * IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#ifndef SRC_IOT_UTILS_CONFIG_KEYS_H_
#define SRC_IOT_UTILS_CONFIG_KEYS_H_
/** @file
  * @brief Config definition file
  * @details This file contains the configuration keys for the application*/

/** @brief adk namespace*/
namespace adk {

/** @brief Namespace for iotivity */
namespace iotivity {

/** @addtogroup adk_config_def
  * @{ */

/** @brief Configuration keys for iotivity*/
namespace keys {

/** @brief Sets a friendly name to the product. ex: Kitchen, Living Room etc.*/
const char* kDeviceFriendlyName = "IoTivity.device_friendly_name";
/** @brief Sets the name of the company manufacturing the product*/
const char* kManufacturerName = "IoTivity.manufacturer_name";
/** @brief Sets the URL of the comapany that is manufacturing the product */
const char* kManufacturerURL = "IoTivity.manufacturer_url";
/** @brief Sets the model number of the product */
const char* kModelNumber = "IoTivity.model_number";
/** @brief Sets the version of the hardware in the product */
const char* kHardwareVersion = "IoTivity.hardware_version";
}  // namespace keys
/**  @} adk_config_def*/
}  // namespace iotivity
}  // namespace adk

#endif  // SRC_IOT_UTILS_CONFIG_KEYS_H_
