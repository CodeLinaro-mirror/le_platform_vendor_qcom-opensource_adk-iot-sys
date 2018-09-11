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

#include "adk_ipc/adk_ipc.h"

#include <tuple>

#include "utils/log.h"

namespace adk {
namespace iotivity_iotsys {

static const char kIpcConnectivityManagerNamespace[] = "connectivity";
static const char kIpcVoiceUINamespace[] = "Voiceui";
static const char kIpcIotSysNamespace[] = "iotsys";

AdkIpc* AdkIpc::getInstance() {
    static AdkIpc instance;
    return &instance;
}

AdkIpc::AdkIpc()
    : adk::ipc::Listener("com.qualcomm.qti.adk.Events1"), adk::ipc::Emitter("com.qualcomm.qti.adk.iotsys.status1") {
}

bool AdkIpc::LaunchConnection() {
    return adk::ipc::Listener::LaunchConnection() && adk::ipc::Emitter::LaunchConnection();
}

bool AdkIpc::StartSignalListeners() {
    LogInfo("AdkIpc::StartSignalListeners");

    // wifi signals
    ListenMessageSignalWithArgs(
        std::bind(&AdkIpc::wifiConnected, this, std::placeholders::_1),
        {{0, kIpcConnectivityManagerNamespace}, {1, "wifi.connected"}});
    ListenMessageSignalWithArgs(
        std::bind(&AdkIpc::wifiDisconnected, this, std::placeholders::_1),
        {{0, kIpcConnectivityManagerNamespace}, {1, "wifi.disconnected"}});

    // bt signals
    ListenMessageSignalWithArgs(
        std::bind(&AdkIpc::btAdapterEnabled, this, std::placeholders::_1),
        {{0, kIpcConnectivityManagerNamespace}, {1, "bt.enabled"}});
    ListenMessageSignalWithArgs(
        std::bind(&AdkIpc::btAdapterDisabled, this, std::placeholders::_1),
        {{0, kIpcConnectivityManagerNamespace}, {1, "bt.disabled"}});
    ListenMessageSignalWithArgs(
        std::bind(&AdkIpc::btDeviceConnected, this, std::placeholders::_1),
        {{0, kIpcConnectivityManagerNamespace}, {1, "bt.connected"}});
    ListenMessageSignalWithArgs(
        std::bind(&AdkIpc::btDeviceDisconnected, this, std::placeholders::_1),
        {{0, kIpcConnectivityManagerNamespace}, {1, "bt.disconnected"}});
    ListenMessageSignalWithArgs(
        std::bind(&AdkIpc::btScanResult, this, std::placeholders::_1),
        {{0, kIpcConnectivityManagerNamespace}, {1, "bt.scan_result"}});
    ListenMessageSignalWithArgs(
        std::bind(&AdkIpc::btScanStopped, this, std::placeholders::_1),
        {{0, kIpcConnectivityManagerNamespace}, {1, "bt.scan_stopped"}});
    ListenMessageSignalWithArgs(
        std::bind(&AdkIpc::btErrorResponse, this, std::placeholders::_1),
        {{0, kIpcConnectivityManagerNamespace}, {1, "bt.error_response"}});
    ListenMessageSignalWithArgs(
        std::bind(&AdkIpc::btDevicePaired, this, std::placeholders::_1),
        {{0, kIpcConnectivityManagerNamespace}, {1, "bt.paired"}});
    ListenMessageSignalWithArgs(
        std::bind(&AdkIpc::btDeviceUnpaired, this, std::placeholders::_1),
        {{0, kIpcConnectivityManagerNamespace}, {1, "bt.unpaired"}});
    ListenMessageSignalWithArgs(
        std::bind(&AdkIpc::btPairedListCleared, this, std::placeholders::_1),
        {{0, kIpcConnectivityManagerNamespace}, {1, "bt.cleared_paired_list"}});
    ListenMessageSignalWithArgs(
        std::bind(&AdkIpc::btGetPairedDevicesResult, this, std::placeholders::_1),
        {{0, kIpcConnectivityManagerNamespace}, {1, "bt.paired_list"}});
    ListenMessageSignalWithArgs(
        std::bind(&AdkIpc::btDiscoverable, this, std::placeholders::_1),
        {{0, kIpcConnectivityManagerNamespace}, {1, "bt.discoverable"}});
    ListenMessageSignalWithArgs(
        std::bind(&AdkIpc::btAdapterState, this, std::placeholders::_1),
        {{0, kIpcConnectivityManagerNamespace}, {1, "bt.state"}});

    // voice ui signals
    ListenMessageSignalWithArgs(
        std::bind(&AdkIpc::voiceUIDbUpdated, this, std::placeholders::_1),
        {{0, kIpcVoiceUINamespace}, {1, "voiceui_db_updated"}});
    ListenMessageSignalWithArgs(
        std::bind(&AdkIpc::authenticateAvs, this, std::placeholders::_1),
        {{0, kIpcVoiceUINamespace}, {1, "authenticate_avs"}});
    ListenMessageSignalWithArgs(
        std::bind(&AdkIpc::avsOnBoardingError, this, std::placeholders::_1),
        {{0, kIpcVoiceUINamespace}, {1, "onboarding_error"}});
    ListenMessageSignalWithArgs(
        std::bind(&AdkIpc::avsOnboardingSuccess, this, std::placeholders::_1),
        {{0, kIpcVoiceUINamespace}, {1, "onboarding_success"}});

    return true;
}

bool AdkIpc::StartServerService() {
    return true;
}

void AdkIpc::registerSystemSettingsListener(SystemSettingsListener* listener) {
    system_settings_listener_ = listener;
}

void AdkIpc::registerNetworkSettingsListener(
    NetworkSettingsListener* listener) {
    network_settings_listener_ = listener;
}

void AdkIpc::registerBluetoothSettingsListener(
    BluetoothSettingsListener* listener) {
    bt_settings_listener_ = listener;
}

void AdkIpc::registerVoiceUISettingsListener(
    VoiceUISettingsListener* listener) {
    voiceui_settings_listener_ = listener;
}

bool AdkIpc::deviceFriendlyNameChanged(const std::string& device_friendly_name) {
    LogInfo("AdkIpc::deviceFriendlyNameChanged");
    std::map<std::string, AdkVariant> args;
    args.emplace("name", AdkVariant::encode<std::string>(device_friendly_name));
    auto event = std::make_tuple(kIpcIotSysNamespace,
        "device_friendly_name_updated", args);
    if (!EmitMessageSignal(event)) {
        LogError("AdkIpc::deviceFriendlyNameChanged failed to send the ipc signal");
        return false;
    }
    return true;
}

bool AdkIpc::enableVoiceUI(bool enable) {
    LogInfo("AdkIpc::enableVoiceUI");
    std::map<std::string, AdkVariant> args;
    args.emplace("voiceui", AdkVariant::encode<bool>(enable));
    std::string command{"disable"};
    if (enable) {
        command = "enable";
    }
    auto event = std::make_tuple(kIpcVoiceUINamespace, command, args);
    if (!EmitMessageSignal(event)) {
        LogError("AdkIpc::enableVoiceUI failed to send the ipc signal");
        return false;
    }
    return true;
}

bool AdkIpc::enableVoiceUIClient(const std::string& client, bool enable) {
    LogInfo("AdkIpc::enableVoiceUIClient");
    std::map<std::string, AdkVariant> args;
    args.emplace("client", AdkVariant::encode<std::string>(client));
    std::string command{"disable_client"};
    if (enable) {
        command = "enable_client";
    }
    auto event = std::make_tuple(kIpcVoiceUINamespace, command, args);
    if (!EmitMessageSignal(event)) {
        LogError("AdkIpc::enableVoiceUIClient failed to send the ipc signal");
        return false;
    }
    return true;
}

bool AdkIpc::setDefaultVoiceUIClient(const std::string& client) {
    LogInfo("AdkIpc::setDefaultVoiceUIClient");
    std::map<std::string, AdkVariant> args;
    args.emplace("client", AdkVariant::encode<std::string>(client));
    auto event =
        std::make_tuple(kIpcVoiceUINamespace, "set_default_client", args);
    if (!EmitMessageSignal(event)) {
        LogError("AdkIpc::setDefaultVoiceUIClient failed to send the ipc signal");
        return false;
    }
    return true;
}

bool AdkIpc::setAvsLocale(const std::string& locale) {
    LogInfo("AdkIpc::setAvsLocale");
    std::map<std::string, AdkVariant> args;
    args.emplace("locale", AdkVariant::encode<std::string>(locale));
    auto event = std::make_tuple(kIpcVoiceUINamespace, "set_avs_locale", args);
    if (!EmitMessageSignal(event)) {
        LogError("AdkIpc::setAvsLocale failed to send the ipc signal");
        return false;
    }
    return true;
}

bool AdkIpc::startOnboarding(const std::string& client) {
    LogInfo("AdkIpc::startOnboarding");
    std::map<std::string, AdkVariant> args;
    args.emplace("client", AdkVariant::encode<std::string>(client));
    auto event = std::make_tuple(kIpcVoiceUINamespace, "start_onboarding", args);
    if (!EmitMessageSignal(event)) {
        LogError("AdkIpc::startOnboarding failed to send the ipc signal");
        return false;
    }
    return true;
}

bool AdkIpc::setModularClientAlertFile(const std::string& path) {
    LogInfo("AdkIpc::setModularClientAlertFile");
    std::map<std::string, AdkVariant> args;
    args.emplace("path", AdkVariant::encode<std::string>(path));
    auto event =
        std::make_tuple(kIpcVoiceUINamespace, "set_modular_client_props", args);
    if (!EmitMessageSignal(event)) {
        LogError("AdkIpc::setModularClientAlertFile failed to send the ipc signal");
        return false;
    }
    return true;
}

bool AdkIpc::setModularClientLanguage(const std::string& lang) {
    LogInfo("AdkIpc::setModularClientLanguage");
    std::map<std::string, AdkVariant> args;
    args.emplace("language", AdkVariant::encode<std::string>(lang));
    auto event =
        std::make_tuple(kIpcVoiceUINamespace, "set_modular_client_props", args);
    if (!EmitMessageSignal(event)) {
        LogError("AdkIpc::setModularClientLanguage failed to send the ipc signal");
        return false;
    }
    return true;
}

bool AdkIpc::setSelectedASRProvider(const std::string& asr_provider) {
    LogInfo("AdkIpc::setSelectedASRProvider");
    std::map<std::string, AdkVariant> args;
    args.emplace("asr", AdkVariant::encode<std::string>(asr_provider));
    auto event =
        std::make_tuple(kIpcVoiceUINamespace, "set_modular_client_props", args);
    if (!EmitMessageSignal(event)) {
        LogError("AdkIpc::setSelectedASRProvider failed to send the ipc signal");
        return false;
    }
    return true;
}

bool AdkIpc::setSelectedTTSProvider(const std::string& tts_provider) {
    LogInfo("AdkIpc::setSelectedTTSProvider");
    std::map<std::string, AdkVariant> args;
    args.emplace("tts", AdkVariant::encode<std::string>(tts_provider));
    auto event =
        std::make_tuple(kIpcVoiceUINamespace, "set_modular_client_props", args);
    if (!EmitMessageSignal(event)) {
        LogError("AdkIpc::setSelectedTTSProvider failed to send the ipc signal");
        return false;
    }
    return true;
}

bool AdkIpc::setSelectedNLUProvider(const std::string& nlu_provider) {
    LogInfo("AdkIpc::setSelectedNLUProvider");
    std::map<std::string, AdkVariant> args;
    args.emplace("nlu", AdkVariant::encode<std::string>(nlu_provider));
    auto event =
        std::make_tuple(kIpcVoiceUINamespace, "set_modular_client_props", args);
    if (!EmitMessageSignal(event)) {
        LogError("AdkIpc::setSelectedNLUProvider failed to send the ipc signal");
        return false;
    }
    return true;
}

bool AdkIpc::enableBt(bool enable) {
    LogInfo("AdkIpc::enableBt");
    std::map<std::string, AdkVariant> args;
    args.emplace("key", AdkVariant::encode<std::string>(""));
    std::string command;
    if (enable) {
        command = "bt.enable";
    } else {
        command = "bt.disable";
    }
    auto event =
        std::make_tuple(kIpcConnectivityManagerNamespace, command, args);
    if (!EmitMessageSignal(event)) {
        LogError("AdkIpc::enableBt failed to send the ipc signal");
        return false;
    }
    return true;
}

bool AdkIpc::startBtScan() {
    LogInfo("AdkIpc::startBtScan");
    std::map<std::string, AdkVariant> args;
    args.emplace("key", AdkVariant::encode<std::string>(""));
    auto event =
        std::make_tuple(kIpcConnectivityManagerNamespace, "bt.scan_start", args);
    if (!EmitMessageSignal(event)) {
        LogError("AdkIpc::startBtScan failed to send the ipc signal");
        return false;
    }
    return true;
}

bool AdkIpc::stopBtScan() {
    LogInfo("AdkIpc::stopBtScan");
    std::map<std::string, AdkVariant> args;
    args.emplace("key", AdkVariant::encode<std::string>(""));
    auto event =
        std::make_tuple(kIpcConnectivityManagerNamespace, "bt.scan_stop", args);
    if (!EmitMessageSignal(event)) {
        LogError("AdkIpc::stopBtScan failed to send the ipc signal");
        return false;
    }
    return true;
}

bool AdkIpc::pairBtDevice(const std::string& address) {
    LogInfo("AdkIpc::pairBtDevice");
    std::map<std::string, AdkVariant> args;
    args.emplace("address", AdkVariant::encode<std::string>(address));
    auto event =
        std::make_tuple(kIpcConnectivityManagerNamespace, "bt.pair", args);
    if (!EmitMessageSignal(event)) {
        LogError("AdkIpc::pairBtDevice failed to send the ipc signal");
        return false;
    }
    return true;
}

bool AdkIpc::unpairBtDevice(const std::string& address) {
    LogInfo("AdkIpc::unpairBtDevice");
    std::map<std::string, AdkVariant> args;
    args.emplace("address", AdkVariant::encode<std::string>(address));
    auto event =
        std::make_tuple(kIpcConnectivityManagerNamespace, "bt.unpair", args);
    if (!EmitMessageSignal(event)) {
        LogError("AdkIpc::unpairBtDevice failed to send the ipc signal");
        return false;
    }
    return true;
}

bool AdkIpc::getPairedBtDevices() {
    LogInfo("AdkIpc::getPairedBtDevices");
    std::map<std::string, AdkVariant> args;
    args.emplace("key", AdkVariant::encode<std::string>(""));
    auto event = std::make_tuple(kIpcConnectivityManagerNamespace,
        "bt.get_paired_list", args);
    if (!EmitMessageSignal(event)) {
        LogError("AdkIpc::getPairedBtDevices failed to send the ipc signal");
        return false;
    }
    return true;
}

bool AdkIpc::connectBtDevice(const std::string& address) {
    LogInfo("AdkIpc::connectBtDevice");
    std::map<std::string, AdkVariant> args;
    args.emplace("address", AdkVariant::encode<std::string>(address));
    auto event =
        std::make_tuple(kIpcConnectivityManagerNamespace, "bt.connect", args);
    if (!EmitMessageSignal(event)) {
        LogError("AdkIpc::connectBtDevice failed to send the ipc signal");
        return false;
    }
    return true;
}

bool AdkIpc::disconnectBtDevice(const std::string& address) {
    LogInfo("AdkIpc::disconnectBtDevice");
    std::map<std::string, AdkVariant> args;
    args.emplace("address", AdkVariant::encode<std::string>(address));
    auto event =
        std::make_tuple(kIpcConnectivityManagerNamespace, "bt.disconnect", args);
    if (!EmitMessageSignal(event)) {
        LogError("AdkIpc::disconnectBtDevice failed to send the ipc signal");
        return false;
    }
    return true;
}

bool AdkIpc::clearPairedBtDevices() {
    LogInfo("AdkIpc::clearPairedBtDevices");
    std::map<std::string, AdkVariant> args;
    auto event = std::make_tuple(kIpcConnectivityManagerNamespace,
        "bt.clear_paired_list", args);
    if (!EmitMessageSignal(event)) {
        LogError("AdkIpc::clearPairedBtDevices failed to send the ipc signal");
        return false;
    }
    return true;
}

bool AdkIpc::enterBtDiscoveryMode(int timeoutSecs) {
    LogInfo("AdkIpc::enterBtDiscoveryMode");
    std::map<std::string, AdkVariant> args;
    args.emplace("timeout", AdkVariant::encode<std::string>(std::to_string(timeoutSecs)));
    auto event = std::make_tuple(kIpcConnectivityManagerNamespace,
        "bt.set_discoverable", args);
    if (!EmitMessageSignal(event)) {
        LogError("AdkIpc::enterBtDiscoveryMode failed to send the ipc signal");
        return false;
    }
    return true;
}

bool AdkIpc::getBtAdapterState() {
    LogInfo("AdkIpc::getBtAdapterState");
    std::map<std::string, AdkVariant> args;
    args.emplace("key", AdkVariant::encode<std::string>(""));
    auto event =
        std::make_tuple(kIpcConnectivityManagerNamespace, "bt.get_state", args);
    if (!EmitMessageSignal(event)) {
        LogError("AdkIpc::getBtAdapterState failed to send the ipc signal");
        return false;
    }
    return true;
}

bool AdkIpc::cancelBtDiscoveryMode() {
    LogInfo("AdkIpc::cancelBtDiscoveryMode");
    std::map<std::string, AdkVariant> args;
    auto event = std::make_tuple(
        kIpcConnectivityManagerNamespace, "bt.exit_discoverable",
        args);
    if (!EmitMessageSignal(event)) {
        LogError("AdkIpc::cancelBtDiscoveryMode failed to send the ipc signal");
        return false;
    }
    return true;
}

void AdkIpc::wifiConnected(AdkMessageSignalPayload message) {
    std::string namespaceRcd = std::get<0>(message);
    std::string propertyRcd = std::get<1>(message);
    std::string ssid, rssi;
    LogInfo("AdkIpc::wifiConnected namespace: %s property: %s",
        namespaceRcd.c_str(), propertyRcd.c_str());
    if (network_settings_listener_ != nullptr) {
        auto payload_map = std::get<2>(message);
        std::map<std::string, std::string> keyValue;

        for (const auto& keyitem : payload_map) {
            std::string key = keyitem.first;
            std::string value = payload_map.at(keyitem.first).as<std::string>();
            keyValue[key] = value;
            LogInfo("AdkIpc::wifiConnected %s : %s", key.c_str(), value.c_str());
        }

        network_settings_listener_->wifiConnected(keyValue["ssid"], keyValue["rssi"]);
    } else {
        LogError("AdkIpc::wifiConnected no registered listener found");
    }
}

void AdkIpc::wifiDisconnected(AdkMessageSignalPayload message) {
    std::string namespaceRcd = std::get<0>(message);
    std::string propertyRcd = std::get<1>(message);
    LogInfo("AdkIpc::wifiDisconnected namespace: %s property: %s",
        namespaceRcd.c_str(), propertyRcd.c_str());
    if (network_settings_listener_ != nullptr) {
        network_settings_listener_->wifiDisconnected();
    } else {
        LogError("AdkIpc::wifiDisconnected no registered listener found");
    }
}

void AdkIpc::btAdapterEnabled(AdkMessageSignalPayload message) {
    std::string namespaceRcd = std::get<0>(message);
    std::string propertyRcd = std::get<1>(message);
    LogInfo("AdkIpc::btAdapterEnabled namespace: %s property: %s",
        namespaceRcd.c_str(), propertyRcd.c_str());
    if (bt_settings_listener_ != nullptr) {
        auto payload_map = std::get<2>(message);
        std::map<std::string, std::string> keyValue;

        for (const auto& keyitem : payload_map) {
            std::string key = keyitem.first;
            std::string value = payload_map.at(keyitem.first).as<std::string>();
            keyValue[key] = value;
            LogInfo("AdkIpc::btAdapterEnabled %s : %s", key.c_str(), value.c_str());
        }
        if (keyValue["status"] == "success") {
            bt_settings_listener_->btAdapterState(true);
        } else {
            LogError("AdkIpc::btAdapterEnabled enable failed");
        }

    } else {
        LogError("AdkIpc::btAdapterEnabled no registered listener found");
    }
}

void AdkIpc::btAdapterDisabled(AdkMessageSignalPayload message) {
    std::string namespaceRcd = std::get<0>(message);
    std::string propertyRcd = std::get<1>(message);
    LogInfo("AdkIpc::btAdapterDisabled namespace: %s property: %s",
        namespaceRcd.c_str(), propertyRcd.c_str());
    if (bt_settings_listener_ != nullptr) {
        auto payload_map = std::get<2>(message);
        std::map<std::string, std::string> keyValue;

        for (const auto& keyitem : payload_map) {
            std::string key = keyitem.first;
            std::string value = payload_map.at(keyitem.first).as<std::string>();
            keyValue[key] = value;
            LogInfo("AdkIpc::btAdapterDisabled %s : %s", key.c_str(), value.c_str());
        }

        if (keyValue["status"] == "success") {
            bt_settings_listener_->btAdapterState(false);
        } else {
            LogError("AdkIpc::btAdapterDisabled disable failed");
        }
    } else {
        LogError("AdkIpc::btAdapterDisabled no registered listener found");
    }
}

void AdkIpc::btDeviceConnected(AdkMessageSignalPayload message) {
    std::string namespaceRcd = std::get<0>(message);
    std::string propertyRcd = std::get<1>(message);
    LogInfo("AdkIpc::btDeviceConnected namespace: %s property: %s",
        namespaceRcd.c_str(), propertyRcd.c_str());

    if (bt_settings_listener_ != nullptr) {
        std::string address, name;
        auto payload_map = std::get<2>(message);
        std::map<std::string, std::string> keyValue;

        for (const auto& keyitem : payload_map) {
            std::string key = keyitem.first;
            std::string value = payload_map.at(keyitem.first).as<std::string>();
            keyValue[key] = value;
            LogInfo("AdkIpc::btDeviceConnected %s : %s", key.c_str(), value.c_str());
        }

        bt_settings_listener_->btDeviceConnectionStateChanged(
            keyValue["name"], keyValue["address"], true);
    } else {
        LogError("AdkIpc::btDeviceConnected no registered listener found");
    }
}

void AdkIpc::btDeviceDisconnected(AdkMessageSignalPayload message) {
    std::string namespaceRcd = std::get<0>(message);
    std::string propertyRcd = std::get<1>(message);
    LogInfo("AdkIpc::btDeviceDisconnected namespace: %s property: %s",
        namespaceRcd.c_str(), propertyRcd.c_str());
    if (bt_settings_listener_ != nullptr) {
        auto payload_map = std::get<2>(message);
        std::map<std::string, std::string> keyValue;
        for (const auto& keyitem : payload_map) {
            std::string key = keyitem.first;
            std::string value = payload_map.at(keyitem.first).as<std::string>();
            keyValue[key] = value;
            LogInfo("AdkIpc::btDeviceDisconnected %s : %s", key.c_str(),
                value.c_str());
        }
        bt_settings_listener_->btDeviceConnectionStateChanged(
            keyValue["name"], keyValue["address"], false);
    } else {
        LogError("AdkIpc::btDeviceDisconnected no registered listener found");
    }
}  // namespace iotivity_iotsys

void AdkIpc::btScanResult(AdkMessageSignalPayload message) {
    std::string namespaceRcd = std::get<0>(message);
    std::string propertyRcd = std::get<1>(message);
    LogInfo("AdkIpc::btScanResult namespace: %s property: %s",
        namespaceRcd.c_str(), propertyRcd.c_str());
    if (bt_settings_listener_ != nullptr) {
        auto payload_map = std::get<2>(message);
        std::map<std::string, std::string> keyValue;

        for (const auto& keyitem : payload_map) {
            std::string key = keyitem.first;
            std::string value = payload_map.at(keyitem.first).as<std::string>();
            keyValue[key] = value;
            LogInfo("AdkIpc::btScanResult %s:%s", key.c_str(), value.c_str());
        }
        bt_settings_listener_->scanResult(keyValue["name"], keyValue["address"]);
    } else {
        LogError("AdkIpc::btScanResult no registered listener found");
    }
}

void AdkIpc::btErrorResponse(AdkMessageSignalPayload message) {
    std::string namespaceRcd = std::get<0>(message);
    std::string propertyRcd = std::get<1>(message);
    LogInfo("AdkIpc::btErrorResponse namespace: %s property: %s",
        namespaceRcd.c_str(), propertyRcd.c_str());
    if (bt_settings_listener_ != nullptr) {
        std::string msg;
        auto payload_map = std::get<2>(message);
        std::map<std::string, std::string> keyValue;

        for (const auto& keyitem : payload_map) {
            std::string key = keyitem.first;
            std::string value = payload_map.at(keyitem.first).as<std::string>();
            keyValue[key] = value;
            LogInfo("AdkIpc::btErrorResponse %s : %s", key.c_str(), value.c_str());
        }

        bt_settings_listener_->btError(keyValue["address"], keyValue["status"]);
    } else {
        LogError("AdkIpc::btErrorResponse no registered listener found");
    }
}

void AdkIpc::btScanStopped(AdkMessageSignalPayload message) {
    std::string namespaceRcd = std::get<0>(message);
    std::string propertyRcd = std::get<1>(message);
    LogInfo("AdkIpc::btScanStopped namespace: %s property: %s",
        namespaceRcd.c_str(), propertyRcd.c_str());
    if (bt_settings_listener_ != nullptr) {
        auto payload_map = std::get<2>(message);
        std::map<std::string, std::string> keyValue;

        for (const auto& keyitem : payload_map) {
            std::string key = keyitem.first;
            std::string value = payload_map.at(keyitem.first).as<std::string>();
            keyValue[key] = value;
            LogInfo("AdkIpc::btScanStopped %s:%s", key.c_str(), value.c_str());
        }

        bt_settings_listener_->btScanStopped(keyValue["status"]);
    } else {
        LogError("AdkIpc::btScanStopped no registered listener found");
    }
}

void AdkIpc::btDevicePaired(AdkMessageSignalPayload message) {
    std::string namespaceRcd = std::get<0>(message);
    std::string propertyRcd = std::get<1>(message);
    LogInfo("AdkIpc::btDevicePaired namespace: %s property: %s",
        namespaceRcd.c_str(), propertyRcd.c_str());

    if (bt_settings_listener_ != nullptr) {
        std::string address, name;
        auto payload_map = std::get<2>(message);
        std::map<std::string, std::string> keyValue;

        for (const auto& keyitem : payload_map) {
            std::string key = keyitem.first;
            std::string value = payload_map.at(keyitem.first).as<std::string>();
            keyValue[key] = value;
            LogInfo("AdkIpc::btDevicePaired %s:%s", key.c_str(), value.c_str());
        }

        bt_settings_listener_->btDevicePairStateChanged(keyValue["name"],
            keyValue["address"], true);
    } else {
        LogError("AdkIpc::btDevicePaired no registered listener found");
    }
}

void AdkIpc::btDeviceUnpaired(AdkMessageSignalPayload message) {
    std::string namespaceRcd = std::get<0>(message);
    std::string propertyRcd = std::get<1>(message);
    LogInfo("AdkIpc::btDeviceUnpaired namespace: %s property: %s",
        namespaceRcd.c_str(), propertyRcd.c_str());

    if (bt_settings_listener_ != nullptr) {
        std::string address, name;
        auto payload_map = std::get<2>(message);
        std::map<std::string, std::string> keyValue;

        for (const auto& keyitem : payload_map) {
            std::string key = keyitem.first;
            std::string value = payload_map.at(keyitem.first).as<std::string>();
            keyValue[key] = value;
            LogInfo("AdkIpc::btDeviceUnpaired %s : %s", key.c_str(), value.c_str());
        }

        bt_settings_listener_->btDevicePairStateChanged(keyValue["name"],
            keyValue["address"], false);
    } else {
        LogError("AdkIpc::btDeviceUnpaired no registered listener found");
    }
}

void AdkIpc::btPairedListCleared(AdkMessageSignalPayload message) {
    std::string namespaceRcd = std::get<0>(message);
    std::string propertyRcd = std::get<1>(message);
    LogInfo("AdkIpc::btPairedListCleared namespace: %s property: %s",
        namespaceRcd.c_str(), propertyRcd.c_str());
    if (bt_settings_listener_ != nullptr) {
        std::string status;
        auto payload_map = std::get<2>(message);
        std::map<std::string, std::string> keyValue;

        for (const auto& keyitem : payload_map) {
            std::string key = keyitem.first;
            std::string value = payload_map.at(keyitem.first).as<std::string>();
            keyValue[key] = value;
            LogInfo("AdkIpc::btPairedListCleared %s : %s", key.c_str(),
                value.c_str());
        }

        bt_settings_listener_->btPairedListCleared(keyValue["status"]);
    } else {
        LogError("AdkIpc::btPairedListCleared no registered listener found");
    }
}

void AdkIpc::btGetPairedDevicesResult(AdkMessageSignalPayload message) {
    std::string namespaceRcd = std::get<0>(message);
    std::string propertyRcd = std::get<1>(message);
    LogInfo("AdkIpc::btGetPairedDevicesResult namespace: %s property: %s",
        namespaceRcd.c_str(), propertyRcd.c_str());
    if (bt_settings_listener_ != nullptr) {
        auto paired_list_recd = std::get<2>(message);
        std::map<std::string, std::string> paired_list;

        for (auto it = paired_list_recd.begin(); it != paired_list_recd.end();
             it++) {
            paired_list[it->first] = it->second.as<std::string>();
            LogInfo("AdkIpc::btGetPairedDevicesResult addr: %s name: %s",
                it->first.c_str(), it->second.as<std::string>().c_str());
        }
        bt_settings_listener_->pairedDevices(std::move(paired_list));
    } else {
        LogError("AdkIpc::btGetPairedDevicesResult no registered listener found");
    }
}

void AdkIpc::btDiscoverable(AdkMessageSignalPayload message) {
    std::string namespaceRcd = std::get<0>(message);
    std::string propertyRcd = std::get<1>(message);
    LogInfo("AdkIpc::btDiscoverable namespace: %s property: %s",
        namespaceRcd.c_str(), propertyRcd.c_str());
    if (bt_settings_listener_ != nullptr) {
        auto payload_map = std::get<2>(message);
        std::map<std::string, std::string> keyValue;

        for (const auto& keyitem : payload_map) {
            std::string key = keyitem.first;
            std::string value = payload_map.at(keyitem.first).as<std::string>();
            keyValue[key] = value;
            LogInfo("AdkIpc::btDiscoverable %s : %s", key.c_str(), value.c_str());
        }

        if (keyValue["status"] == "true") {
            bt_settings_listener_->btDeviceDiscoverabilityStateChanged(true);
            LogInfo("AdkIpc::btDiscoverable true");
        } else if (keyValue["status"] == "false") {
            bt_settings_listener_->btDeviceDiscoverabilityStateChanged(false);
            LogInfo("AdkIpc::btDiscoverable false");
        } else {
            LogError("AdkIpc::btDiscoverable invalid state received: %s",
                keyValue["status"].c_str());
        }
    } else {
        LogError("AdkIpc::btDiscoverable no registered listener found");
    }
}

void AdkIpc::btAdapterState(AdkMessageSignalPayload message) {
    std::string namespaceRcd = std::get<0>(message);
    std::string propertyRcd = std::get<1>(message);
    LogInfo("AdkIpc::btAdapterState namespace: %s property: %s",
        namespaceRcd.c_str(), propertyRcd.c_str());
    if (bt_settings_listener_ != nullptr) {
        auto payload_map = std::get<2>(message);
        std::map<std::string, std::string> keyValue;

        for (const auto& keyitem : payload_map) {
            std::string key = keyitem.first;
            std::string value = payload_map.at(keyitem.first).as<std::string>();
            keyValue[key] = value;
            LogInfo("AdkIpc::btAdapterState %s : %s", key.c_str(), value.c_str());
        }

        if (keyValue["status"] == "enabled") {
            bt_settings_listener_->btAdapterState(true);
            LogInfo("AdkIpc::btAdapterState enabled");
        } else if (keyValue["status"] == "disabled") {
            bt_settings_listener_->btAdapterState(false);
            LogInfo("AdkIpc::btAdapterState disabled");
        } else {
            LogError("AdkIpc::btAdapterState invalid state received: %s",
                keyValue["status"].c_str());
        }
    } else {
        LogError("AdkIpc::btAdapterState no registered listener found");
    }
}

void AdkIpc::voiceUIDbUpdated(AdkMessageSignalPayload message) {
    std::string namespace_rcd = std::get<0>(message);
    std::string property_rcd = std::get<1>(message);
    LogInfo("AdkIpc::voiceUIDbUpdated namespace: %s property: %s",
        namespace_rcd.c_str(), property_rcd.c_str());
    if (voiceui_settings_listener_ != nullptr) {
        voiceui_settings_listener_->voiceUIDbUpdated();
    } else {
        LogError("AdkIpc::voiceUIDbUpdated no registered listener found");
    }
}

void AdkIpc::authenticateAvs(AdkMessageSignalPayload message) {
    std::string namespace_rcd = std::get<0>(message);
    std::string property_rcd = std::get<1>(message);
    LogInfo("AdkIpc::authenticateAvs namespace: %s property: %s",
        namespace_rcd.c_str(), property_rcd.c_str());

    if (voiceui_settings_listener_ != nullptr) {
        std::string url;
        std::string code;
        auto payload_map = std::get<2>(message);

        auto it = payload_map.find("url");
        if (it != payload_map.end()) {
            url = it->second.as<std::string>();
        } else {
            url = "";
            LogError("AdkIpc::authenticateAvs url not found");
        }

        it = payload_map.find("code");
        if (it != payload_map.end()) {
            code = it->second.as<std::string>();
        } else {
            LogError("AdkIpc::authenticateAvs code not found");
        }
        voiceui_settings_listener_->authenticateAvs(url, code);

    } else {
        LogError("AdkIpc::authenticateAvs no registered listener found");
    }
}

void AdkIpc::avsOnBoardingError(AdkMessageSignalPayload message) {
    std::string namespace_rcd = std::get<0>(message);
    std::string property_rcd = std::get<1>(message);
    LogInfo("AdkIpc::avsOnBoardingError namespace: %s property: %s",
        namespace_rcd.c_str(), property_rcd.c_str());

    if (voiceui_settings_listener_ != nullptr) {
        std::string client, error;
        int reattempt = 0;  // time in seconds
        auto payload_map = std::get<2>(message);

        auto it = payload_map.find("client");
        if (it != payload_map.end()) {
            client = it->second.as<std::string>();
        } else {
            LogError("AdkIpc::avsOnBoardingError client not found");
        }
        it = payload_map.find("error");
        if (it != payload_map.end()) {
            error = it->second.as<std::string>();
        } else {
            LogError("AdkIpc::avsOnBoardingError error not found");
        }

        it = payload_map.find("reattempt");
        if (it != payload_map.end()) {
            reattempt = it->second.as<std::int32_t>();
        } else {
            LogError("AdkIpc::avsOnBoardingError error not found");
        }
        voiceui_settings_listener_->avsOnBoardingError(client, error, reattempt);

    } else {
        LogError("AdkIpc::avsOnBoardingError no registered listener found");
    }
}

void AdkIpc::avsOnboardingSuccess(AdkMessageSignalPayload message) {
    std::string namespace_rcd = std::get<0>(message);
    std::string property_rcd = std::get<1>(message);
    LogInfo("AdkIpc::avsOnboardingSuccess namespace: %s property: %s",
        namespace_rcd.c_str(), property_rcd.c_str());

    if (voiceui_settings_listener_ != nullptr) {
        bool status;

        auto payload_map = std::get<2>(message);
        auto it = payload_map.find("onboarding_success");
        if (it != payload_map.end()) {
            status = it->second.as<bool>();
        } else {
            LogError("AdkIpc::avsOnboardingSuccess status not found");
        }
        voiceui_settings_listener_->avsOnboardingSuccess(status);
    } else {
        LogError("AdkIpc::avsOnboardingSuccess no registered listener found");
    }
}

}  // namespace iotivity_iotsys
}  // namespace adk
