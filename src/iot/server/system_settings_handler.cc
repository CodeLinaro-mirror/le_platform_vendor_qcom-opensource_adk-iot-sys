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

#include "iot/server/system_settings_handler.h"

#include "adk_ipc/adk_ipc.h"
#include "iot/server/controller.h"
#include "utils/log.h"

namespace adk {
namespace iotivity_iotsys {

#if defined(IOTSYS_CONFIG_FILENAME)
const char kConfigSettingsDatabaseFilePath[] = IOTSYS_CONFIG_FILENAME;
#else
const char kConfigSettingsDatabaseFilePath[] = IOTSYS_DB_PATH;
#endif

const char kFirmwareVer[] = "vipertooth-v1.0";
const int kSystemSettingsDummyNumber = 100;

SystemSettingsHandler::SystemSettingsHandler(Controller* controller)
    : adk_ipc_(AdkIpc::getInstance()), controller_(controller) {
    config_ = adk::config::Config::Create(kConfigSettingsDatabaseFilePath);
    LogInfo("SystemSettingsHandler::SystemSettingsHandler");
    if (!config_) {
        LogError(
            "SystemSettingsHandler: Failed to initialize the SystemSettings config "
            "database: %s",
            kConfigSettingsDatabaseFilePath);
    }
}

std::tuple<OCEntityHandlerResult, OCRepresentation>
SystemSettingsHandler::getSystemSettings() {
    LogInfo("SystemSettingsHandler::getSystemSettings");

    SystemServerAttr attr;
    OCRepresentation rep;
    std::string device_friendly_name;
    if (!config_->Read(&device_friendly_name,
            "iotsys.settings.system.devicefriendlyname")) {
        LogError("SystemSettingsHandler::getSystemSettings device_friendly_name- Error Reading Database");
        return std::make_tuple(OC_EH_ERROR, rep);
    }

    BatteryStatusServerAttr bat_attr;
    bat_attr.setBatteryPowered(true);
    bat_attr.setChargeLevel(kSystemSettingsDummyNumber);           // percentage
    bat_attr.setTimeTillDischarge(kSystemSettingsDummyNumber);  // seconds
    attr.setBatteryStatus(bat_attr);
    attr.setDeviceFriendlyName(device_friendly_name);
    attr.setFirmwareVersion(kFirmwareVer);
    attr.setManufacturer("");
    attr.setModel("");

    return std::make_tuple(OC_EH_OK, attr.pack());
}

OCEntityHandlerResult SystemSettingsHandler::postSystemSettings(SystemServerAttr attr) {
    LogInfo("SystemSettingsHandler::postSystemSettings");

    std::unordered_set<std::string> unpacked = attr.unpackedAttributes();
    if (unpacked.find(std::string(kDeviceFriendlyName)) != unpacked.end()) {
        LogError("SystemSettingsHandler::postSystemSettings DeviceFriendlyName attribute not found");
        return OC_EH_BAD_REQ;
    }
    std::string device_friendly_name = attr.getDeviceFriendlyName();
    if (device_friendly_name.empty()) {
        LogError("INVALID REQUEST");
        return OC_EH_BAD_REQ;
    }
    if (!config_->Write(device_friendly_name, "iotsys.settings.system.devicefriendlyname")) {
       LogError("SystemSettingsHandler::postSystemSettings device_friendly_name- "
                "Error Writing Database");
       return OC_EH_ERROR;
    }
    if (!adk_ipc_->deviceFriendlyNameChanged(device_friendly_name)) {
        LogError("SystemSettingsHandler::PostSystemSettings Failed to send deviceFriendlyNameChanged signal");
        return OC_EH_ERROR;
    }
    controller_->notifySystemSettings(attr.pack());
    return OC_EH_OK;
}

OCEntityHandlerResult SystemSettingsHandler::factoryReset() {
    LogInfo("SystemSettingsHandler::factoryReset");
    return OC_EH_OK;
}

OCEntityHandlerResult SystemSettingsHandler::restart() {
    LogInfo("SystemSettingsHandler::restart");
    return OC_EH_OK;
}

}  // namespace iotivity_iotsys
}  // namespace adk
