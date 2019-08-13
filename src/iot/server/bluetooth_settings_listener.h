/*
 * Copyright (c) 2018-2019, The Linux Foundation. All rights reserved.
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

#ifndef SRC_IOT_SERVER_BLUETOOTH_SETTINGS_LISTENER_H_
#define SRC_IOT_SERVER_BLUETOOTH_SETTINGS_LISTENER_H_

#include "iot/autogen/resource_attributes_server.h"

namespace adk {
namespace iotivity_iotsys {

struct BtPairedDevice {
    bool received_name;
    std::string name;
    bool received_address;
    std::string address;
    bool received_connected;
    bool connected;
};

class BluetoothSettingsListener {
 public:
    virtual ~BluetoothSettingsListener() = default;
    virtual void btAdapterState(bool enabled) = 0;
    virtual void btDeviceDiscoverabilityStateChanged(bool discoverable) = 0;
    virtual void pairedDevices(const std::vector<BtPairedDevice>& paired_devices) = 0;
    virtual void scanResult(const std::string& name, const std::string& address) = 0;
    virtual void btScanStopped(const std::string& status) = 0;
    virtual void btDevicePairStateChanged(const std::string& name, const std::string& address,
        bool paired) = 0;
    virtual void btDeviceConnectionStateChanged(const std::string& name,
        const std::string& address, bool connected) = 0;
    virtual void btPairedListCleared(const std::string& status) = 0;
    virtual void btError(const std::string& address, const std::string& status) = 0;
};

}  // namespace iotivity_iotsys
}  // namespace adk

#endif  // SRC_IOT_SERVER_BLUETOOTH_SETTINGS_LISTENER_H_
