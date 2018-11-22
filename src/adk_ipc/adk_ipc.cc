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

static const char kIPCName[] = "iotsys";

AdkIpc::AdkIpc()
    : message_service_(kIPCName) {
}

AdkIpc* AdkIpc::getInstance() {
    static AdkIpc instance;
    return &instance;
}

bool AdkIpc::Start() {
    if (!message_service_.Initialise()) {
        return false;
    }

    message_service_.Subscribe(
        adk::msg::AdkMessage::kConnectivityWifiConnected,
        std::bind(&AdkIpc::wifiConnected, this, std::placeholders::_1));

    message_service_.Subscribe(
        adk::msg::AdkMessage::kConnectivityBtEnabled,
        std::bind(&AdkIpc::btAdapterEnabled, this, std::placeholders::_1));

    message_service_.Subscribe(
        adk::msg::AdkMessage::kConnectivityBtDisabled,
        std::bind(&AdkIpc::btAdapterDisabled, this, std::placeholders::_1));

    message_service_.Subscribe(
        adk::msg::AdkMessage::kConnectivityBtConnected,
        std::bind(&AdkIpc::btDeviceConnected, this, std::placeholders::_1));

    message_service_.Subscribe(
        adk::msg::AdkMessage::kConnectivityBtDisconnected,
        std::bind(&AdkIpc::btDeviceDisconnected, this, std::placeholders::_1));

    message_service_.Subscribe(
        adk::msg::AdkMessage::kConnectivityBtScanresult,
        std::bind(&AdkIpc::btScanResult, this, std::placeholders::_1));

    message_service_.Subscribe(
        adk::msg::AdkMessage::kConnectivityBtScanstopped,
        std::bind(&AdkIpc::btScanStopped, this, std::placeholders::_1));

    message_service_.Subscribe(
        adk::msg::AdkMessage::kConnectivityBtErrorresponse,
        std::bind(&AdkIpc::btErrorResponse, this, std::placeholders::_1));

    message_service_.Subscribe(
        adk::msg::AdkMessage::kConnectivityBtPaired,
        std::bind(&AdkIpc::btDevicePaired, this, std::placeholders::_1));

    message_service_.Subscribe(
        adk::msg::AdkMessage::kConnectivityBtUnpaired,
        std::bind(&AdkIpc::btDeviceUnpaired, this, std::placeholders::_1));

    message_service_.Subscribe(
        adk::msg::AdkMessage::kConnectivityBtClearpairedlist,
        std::bind(&AdkIpc::btPairedListCleared, this, std::placeholders::_1));

    message_service_.Subscribe(adk::msg::AdkMessage::kConnectivityBtPairlist,
        std::bind(&AdkIpc::btGetPairedDevicesResult, this,
            std::placeholders::_1));

    message_service_.Subscribe(
        adk::msg::AdkMessage::kConnectivityBtDiscoverable,
        std::bind(&AdkIpc::btDiscoverable, this, std::placeholders::_1));

    message_service_.Subscribe(
        adk::msg::AdkMessage::kConnectivityBtState,
        std::bind(&AdkIpc::btAdapterState, this, std::placeholders::_1));

    message_service_.Subscribe(
        adk::msg::AdkMessage::kVoiceuiDatabaseUpdated,
        std::bind(&AdkIpc::voiceUIDbUpdated, this, std::placeholders::_1));

    message_service_.Subscribe(
        adk::msg::AdkMessage::kVoiceuiAuthenticateAvs,
        std::bind(&AdkIpc::authenticateAvs, this, std::placeholders::_1));

    message_service_.Subscribe(
        adk::msg::AdkMessage::kVoiceuiAvsOnboardingError,
        std::bind(&AdkIpc::avsOnBoardingError, this, std::placeholders::_1));
    //    ListenMessageSignalWithArgs(
    //        std::bind(&AdkIpc::wifiDisconnected, this, std::placeholders::_1),
    //        {{0, kIpcConnectivityManagerNamespace}, {1, "wifi.disconnected"}});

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

bool AdkIpc::deviceFriendlyNameChanged(
    const std::string& device_friendly_name) {
    LogInfo("AdkIpc::deviceFriendlyNameChanged");

    adk::msg::AdkMessage message;
    auto name_changed_message =
        message.mutable_iotsys_device_friendly_name_updated();
    name_changed_message->set_name(device_friendly_name);
    if (!message_service_.Send(message)) {
        LogError("AdkIpc::deviceFriendlyNameChanged failed to send the ipc signal");
        return false;
    }
    return true;
}

bool AdkIpc::enableVoiceUI(bool enable) {
    LogInfo("AdkIpc::enableVoiceUI");
    adk::msg::AdkMessage message;
    auto status_message = message.mutable_voiceui_status();
    status_message->set_client("ALL");
    status_message->set_status(enable);
    if (!message_service_.Send(message)) {
        LogError("AdkIpc::enableVoiceUI failed to send the ipc signal");
        return false;
    }
    return true;
}

bool AdkIpc::enableVoiceUIClient(const std::string& client, bool enable) {
    LogInfo("AdkIpc::enableVoiceUIClient");
    adk::msg::AdkMessage message;
    auto status_message = message.mutable_voiceui_status();
    status_message->set_client(client);
    status_message->set_status(enable);
    if (!message_service_.Send(message)) {
        LogError("AdkIpc::enableVoiceUIClient failed to send the ipc signal");
        return false;
    }
    return true;
}

bool AdkIpc::setDefaultVoiceUIClient(const std::string& client) {
    LogInfo("AdkIpc::setDefaultVoiceUIClient");
    adk::msg::AdkMessage message;
    auto default_client_message = message.mutable_voiceui_set_default_client();
    default_client_message->set_client(client);
    if (!message_service_.Send(message)) {
        LogError("AdkIpc::setDefaultVoiceUIClient failed to send the ipc signal");
        return false;
    }
    return true;
}

bool AdkIpc::setAvsLocale(const std::string& locale) {
    LogInfo("AdkIpc::setAvsLocale");
    adk::msg::AdkMessage message;
    auto avs_locale_message = message.mutable_voiceui_set_avs_locale();
    avs_locale_message->set_locale(locale);
    if (!message_service_.Send(message)) {
        LogError("AdkIpc::setAvsLocale failed to send the ipc signal");
        return false;
    }
    return true;
}

bool AdkIpc::startOnboarding(const std::string& client) {
    LogInfo("AdkIpc::startOnboarding");
    adk::msg::AdkMessage message;
    auto start_onboarding_message = message.mutable_voiceui_start_onboarding();
    start_onboarding_message->set_client(client);
    if (!message_service_.Send(message)) {
        LogError("AdkIpc::startOnboarding failed to send the ipc signal");
        return false;
    }
    return true;
}

bool AdkIpc::setModularClientAlertFile(const std::string& path) {
    LogInfo("AdkIpc::setModularClientAlertFile");
    adk::msg::AdkMessage message;
    auto modular_client_props_message =
        message.mutable_voiceui_set_modular_client_props();
    modular_client_props_message->set_path(path);
    if (!message_service_.Send(message)) {
        LogError("AdkIpc::setModularClientAlertFile failed to send the ipc signal");
        return false;
    }
    return true;
}

bool AdkIpc::setModularClientLanguage(const std::string& lang) {
    LogInfo("AdkIpc::setModularClientLanguage");
    adk::msg::AdkMessage message;
    auto modular_client_props_message =
        message.mutable_voiceui_set_modular_client_props();
    modular_client_props_message->set_language(lang);
    if (!message_service_.Send(message)) {
        LogError("AdkIpc::setModularClientLanguage failed to send the ipc signal");
        return false;
    }
    return true;
}

bool AdkIpc::setSelectedASRProvider(const std::string& asrProvider) {
    LogInfo("AdkIpc::setSelectedASRProvider");
    adk::msg::AdkMessage message;
    auto modular_client_props_message =
        message.mutable_voiceui_set_modular_client_props();
    modular_client_props_message->set_asr(asrProvider);
    if (!message_service_.Send(message)) {
        LogError("AdkIpc::setSelectedASRProvider failed to send the ipc signal");
        return false;
    }
    return true;
}

bool AdkIpc::setSelectedTTSProvider(const std::string& ttsProvider) {
    LogInfo("AdkIpc::setSelectedTTSProvider");
    adk::msg::AdkMessage message;
    auto modular_client_props_message =
        message.mutable_voiceui_set_modular_client_props();
    modular_client_props_message->set_tts(ttsProvider);
    if (!message_service_.Send(message)) {
        LogError("AdkIpc::setSelectedTTSProvider failed to send the ipc signal");
        return false;
    }
    return true;
}

bool AdkIpc::setSelectedNLUProvider(const std::string& nluProvider) {
    LogInfo("AdkIpc::setSelectedNLUProvider");
    adk::msg::AdkMessage message;
    auto modular_client_props_message =
        message.mutable_voiceui_set_modular_client_props();
    modular_client_props_message->set_nlu(nluProvider);
    if (!message_service_.Send(message)) {
        LogError("AdkIpc::setSelectedNLUProvider failed to send the ipc signal");
        return false;
    }
    return true;
}

bool AdkIpc::enableBt(bool enable) {
    LogInfo("AdkIpc::enableBt");
    adk::msg::AdkMessage message;
    if (enable) {
        message.mutable_connectivity_bt_enable();
    } else {
        message.mutable_connectivity_bt_disable();
    }
    if (!message_service_.Send(message)) {
        LogError("AdkIpc::enableBt failed to send the ipc signal");
        return false;
    }
    return true;
}

bool AdkIpc::startBtScan() {
    LogInfo("AdkIpc::startBtScan");
    adk::msg::AdkMessage message;
    message.mutable_connectivity_bt_scanstart();
    if (!message_service_.Send(message)) {
        LogError("AdkIpc::startBtScan failed to send the ipc signal");
        return false;
    }
    return true;
}

bool AdkIpc::stopBtScan() {
    LogInfo("AdkIpc::stopBtScan");
    adk::msg::AdkMessage message;
    message.mutable_connectivity_bt_scanstop();
    if (!message_service_.Send(message)) {
        LogError("AdkIpc::stopBtScan failed to send the ipc signal");
        return false;
    }
    return true;
}

bool AdkIpc::pairBtDevice(const std::string& address) {
    LogInfo("AdkIpc::pairBtDevice");
    adk::msg::AdkMessage message;
    auto pair_device_message = message.mutable_connectivity_bt_pair();
    pair_device_message->set_address(address);
    if (!message_service_.Send(message)) {
        LogError("AdkIpc::pairBtDevice failed to send the ipc signal");
        return false;
    }
    return true;
}

bool AdkIpc::unpairBtDevice(const std::string& address) {
    LogInfo("AdkIpc::unpairBtDevice");
    adk::msg::AdkMessage message;
    auto pair_device_message = message.mutable_connectivity_bt_unpair();
    pair_device_message->set_address(address);
    if (!message_service_.Send(message)) {
        LogError("AdkIpc::unpairBtDevice failed to send the ipc signal");
        return false;
    }
    return true;
}

bool AdkIpc::getPairedBtDevices() {
    LogInfo("AdkIpc::getPairedBtDevices");
    adk::msg::AdkMessage message;
    message.mutable_connectivity_bt_getpairedlist();
    if (!message_service_.Send(message)) {
        LogError("AdkIpc::getPairedBtDevices failed to send the ipc signal");
        return false;
    }
    return true;
}

bool AdkIpc::connectBtDevice(const std::string& address) {
    LogInfo("AdkIpc::connectBtDevice");
    adk::msg::AdkMessage message;
    auto connect_message = message.mutable_connectivity_bt_connect();
    connect_message->set_address(address);
    if (!message_service_.Send(message)) {
        LogError("AdkIpc::connectBtDevice failed to send the ipc signal");
        return false;
    }
    return true;
}

bool AdkIpc::disconnectBtDevice(const std::string& address) {
    LogInfo("AdkIpc::disconnectBtDevice");
    adk::msg::AdkMessage message;
    auto disconnect_message = message.mutable_connectivity_bt_disconnect();
    disconnect_message->set_address(address);
    if (!message_service_.Send(message)) {
        LogError("AdkIpc::disconnectBtDevice failed to send the ipc signal");
        return false;
    }
    return true;
}

bool AdkIpc::clearPairedBtDevices() {
    LogInfo("AdkIpc::clearPairedBtDevices");
    adk::msg::AdkMessage message;
    message.mutable_connectivity_bt_clearpairedlist();
    if (!message_service_.Send(message)) {
        LogError("AdkIpc::clearPairedBtDevices failed to send the ipc signal");
        return false;
    }
    return true;
}

bool AdkIpc::enterBtDiscoveryMode(int timeoutSecs) {
    LogInfo("AdkIpc::enterBtDiscoveryMode");
    adk::msg::AdkMessage message;
    auto discoverable_message = message.mutable_connectivity_bt_setdiscoverable();
    discoverable_message->set_timeout(timeoutSecs);
    if (!message_service_.Send(message)) {
        LogError("AdkIpc::enterBtDiscoveryMode failed to send the ipc signal");
        return false;
    }
    return true;
}

bool AdkIpc::getBtAdapterState() {
    LogInfo("AdkIpc::getBtAdapterState");
    adk::msg::AdkMessage message;
    message.mutable_connectivity_bt_getstate();
    if (!message_service_.Send(message)) {
        LogError("AdkIpc::getBtAdapterState failed to send the ipc signal");
        return false;
    }
    return true;
}

bool AdkIpc::cancelBtDiscoveryMode() {
    LogInfo("AdkIpc::cancelBtDiscoveryMode");
    adk::msg::AdkMessage message;
    message.mutable_connectivity_bt_setdiscoverable();
    if (!message_service_.Send(message)) {
        LogError("AdkIpc::cancelBtDiscoveryMode failed to send the ipc signal");
        return false;
    }
    return true;
}

void AdkIpc::wifiConnected(adk::msg::AdkMessage message) {
    auto dbus_args = adk::msg::oneof_id_to_dbus_args.at(message.adk_msg_case());
    std::string namespaceRcd = dbus_args.group;
    std::string propertyRcd = dbus_args.name;

    std::string ssid, rssi;
    LogInfo("AdkIpc::wifiConnected namespace: %s property: %s",
        namespaceRcd.c_str(), propertyRcd.c_str());
    if (network_settings_listener_ != nullptr) {
        ssid = message.connectivity_wifi_connected().ssid();
        // wifi connected response does not contain a rssi field.
        rssi = message.connectivity_wifi_connected().ssid();
        network_settings_listener_->wifiConnected(ssid, rssi);
    } else {
        LogError("AdkIpc::wifiConnected no registered listener found");
    }
}  // namespace iotivity_iotsys

void AdkIpc::wifiDisconnected(adk::msg::AdkMessage message) {
    auto dbus_args = adk::msg::oneof_id_to_dbus_args.at(message.adk_msg_case());
    std::string namespaceRcd = dbus_args.group;
    std::string propertyRcd = dbus_args.name;
    LogInfo("AdkIpc::wifiDisconnected namespace: %s property: %s",
        namespaceRcd.c_str(), propertyRcd.c_str());
    if (network_settings_listener_ != nullptr) {
        network_settings_listener_->wifiDisconnected();
    } else {
        LogError("AdkIpc::wifiDisconnected no registered listener found");
    }
}

void AdkIpc::btAdapterEnabled(adk::msg::AdkMessage message) {
    auto dbus_args = adk::msg::oneof_id_to_dbus_args.at(message.adk_msg_case());
    std::string namespaceRcd = dbus_args.group;
    std::string propertyRcd = dbus_args.name;
    LogInfo("AdkIpc::btAdapterEnabled namespace: %s property: %s",
        namespaceRcd.c_str(), propertyRcd.c_str());
    if (bt_settings_listener_ != nullptr) {
        if (message.connectivity_bt_enabled().status() == "success") {
            bt_settings_listener_->btAdapterState(true);
        } else {
            LogError("AdkIpc::wifiDisconnected no registered listener found");
        }
    }
}

void AdkIpc::btAdapterDisabled(adk::msg::AdkMessage message) {
    auto dbus_args = adk::msg::oneof_id_to_dbus_args.at(message.adk_msg_case());
    std::string namespaceRcd = dbus_args.group;
    std::string propertyRcd = dbus_args.name;
    LogInfo("AdkIpc::btAdapterDisabled namespace: %s property: %s",
        namespaceRcd.c_str(), propertyRcd.c_str());
    if (bt_settings_listener_ != nullptr) {
        if (message.connectivity_bt_disabled().status() == "success") {
            bt_settings_listener_->btAdapterState(false);
        } else {
            LogError("AdkIpc::btAdapterDisabled disable failed");
        }
    } else {
        LogError("AdkIpc::btAdapterDisabled no registered listener found");
    }
}

void AdkIpc::btDeviceConnected(adk::msg::AdkMessage message) {
    auto dbus_args = adk::msg::oneof_id_to_dbus_args.at(message.adk_msg_case());
    std::string namespaceRcd = dbus_args.group;
    std::string propertyRcd = dbus_args.name;
    LogInfo("AdkIpc::btDeviceConnected namespace: %s property: %s",
        namespaceRcd.c_str(), propertyRcd.c_str());

    if (bt_settings_listener_ != nullptr) {
        std::string address, name;
        address = message.connectivity_bt_connected().address();
        // bt connected response does not contain a name field.
        name = message.connectivity_bt_connected().address();
        bt_settings_listener_->btDeviceConnectionStateChanged(name, address, true);
    } else {
        LogError("AdkIpc::btDeviceConnected no registered listener found");
    }
}

void AdkIpc::btDeviceDisconnected(adk::msg::AdkMessage message) {
    auto dbus_args = adk::msg::oneof_id_to_dbus_args.at(message.adk_msg_case());
    std::string namespaceRcd = dbus_args.group;
    std::string propertyRcd = dbus_args.name;
    LogInfo("AdkIpc::btDeviceDisconnected namespace: %s property: %s",
        namespaceRcd.c_str(), propertyRcd.c_str());
    if (bt_settings_listener_ != nullptr) {
        std::string address, name;
        address = message.connectivity_bt_disconnected().address();
        // bt disconnected response does not contain a name field.
        name = message.connectivity_bt_disconnected().address();
        bt_settings_listener_->btDeviceConnectionStateChanged(name, address, false);
    } else {
        LogError("AdkIpc::btDeviceDisconnected no registered listener found");
    }
}  // namespace iotivity_iotsys

void AdkIpc::btScanResult(adk::msg::AdkMessage message) {
    auto dbus_args = adk::msg::oneof_id_to_dbus_args.at(message.adk_msg_case());
    std::string namespaceRcd = dbus_args.group;
    std::string propertyRcd = dbus_args.name;
    LogInfo("AdkIpc::btScanResult namespace: %s property: %s",
        namespaceRcd.c_str(), propertyRcd.c_str());
    if (bt_settings_listener_ != nullptr) {
        std::string address, name;
        address = message.connectivity_bt_scanresult().address();
        name = message.connectivity_bt_scanresult().name();
        bt_settings_listener_->scanResult(name, address);
    } else {
        LogError("AdkIpc::btScanResult no registered listener found");
    }
}

void AdkIpc::btErrorResponse(adk::msg::AdkMessage message) {
    auto dbus_args = adk::msg::oneof_id_to_dbus_args.at(message.adk_msg_case());
    std::string namespaceRcd = dbus_args.group;
    std::string propertyRcd = dbus_args.name;
    LogInfo("AdkIpc::btErrorResponse namespace: %s property: %s",
        namespaceRcd.c_str(), propertyRcd.c_str());
    if (bt_settings_listener_ != nullptr) {
        std::string address = message.connectivity_bt_errorresponse().address();
        std::string status = message.connectivity_bt_errorresponse().status();
        bt_settings_listener_->btError(address, status);
    } else {
        LogError("AdkIpc::btErrorResponse no registered listener found");
    }
}

void AdkIpc::btScanStopped(adk::msg::AdkMessage message) {
    auto dbus_args = adk::msg::oneof_id_to_dbus_args.at(message.adk_msg_case());
    std::string namespaceRcd = dbus_args.group;
    std::string propertyRcd = dbus_args.name;
    LogInfo("AdkIpc::btScanStopped namespace: %s property: %s",
        namespaceRcd.c_str(), propertyRcd.c_str());
    if (bt_settings_listener_ != nullptr) {
        bt_settings_listener_->btScanStopped(
            message.connectivity_bt_scanstopped().status());
    } else {
        LogError("AdkIpc::btScanStopped no registered listener found");
    }
}

void AdkIpc::btDevicePaired(adk::msg::AdkMessage message) {
    auto dbus_args = adk::msg::oneof_id_to_dbus_args.at(message.adk_msg_case());
    std::string namespaceRcd = dbus_args.group;
    std::string propertyRcd = dbus_args.name;
    LogInfo("AdkIpc::btDevicePaired namespace: %s property: %s",
        namespaceRcd.c_str(), propertyRcd.c_str());

    if (bt_settings_listener_ != nullptr) {
        std::string address, name;
        address = message.connectivity_bt_paired().address();
        name = message.connectivity_bt_paired().name();
        bt_settings_listener_->btDevicePairStateChanged(name, address, true);
    } else {
        LogError("AdkIpc::btDevicePaired no registered listener found");
    }
}

void AdkIpc::btDeviceUnpaired(adk::msg::AdkMessage message) {
    auto dbus_args = adk::msg::oneof_id_to_dbus_args.at(message.adk_msg_case());
    std::string namespaceRcd = dbus_args.group;
    std::string propertyRcd = dbus_args.name;
    LogInfo("AdkIpc::btDeviceUnpaired namespace: %s property: %s",
        namespaceRcd.c_str(), propertyRcd.c_str());

    if (bt_settings_listener_ != nullptr) {
        std::string address, name;
        address = message.connectivity_bt_unpaired().address();
        name = message.connectivity_bt_unpaired().name();
        bt_settings_listener_->btDevicePairStateChanged(name, address, false);
    } else {
        LogError("AdkIpc::btDeviceUnpaired no registered listener found");
    }
}  // namespace iotivity_iotsys

void AdkIpc::btPairedListCleared(adk::msg::AdkMessage message) {
    auto dbus_args = adk::msg::oneof_id_to_dbus_args.at(message.adk_msg_case());
    std::string namespaceRcd = dbus_args.group;
    std::string propertyRcd = dbus_args.name;
    LogInfo("AdkIpc::btPairedListCleared namespace: %s property: %s",
        namespaceRcd.c_str(), propertyRcd.c_str());
    if (bt_settings_listener_ != nullptr) {
        std::string status;
        status = message.connectivity_bt_clearpairedliststatus().status();
        bt_settings_listener_->btPairedListCleared(status);
    } else {
        LogError("AdkIpc::btPairedListCleared no registered listener found");
    }
}

void AdkIpc::btGetPairedDevicesResult(adk::msg::AdkMessage message) {
    auto dbus_args = adk::msg::oneof_id_to_dbus_args.at(message.adk_msg_case());
    std::string namespaceRcd = dbus_args.group;
    std::string propertyRcd = dbus_args.name;
    LogInfo("AdkIpc::btGetPairedDevicesResult namespace: %s property: %s",
        namespaceRcd.c_str(), propertyRcd.c_str());
    if (bt_settings_listener_ != nullptr) {
        std::map<std::string, std::string> paired_list;
        for (const auto& paired_device :
            message.connectivity_bt_pairlist().bt_pair_list()) {
            paired_list.insert(std::pair<std::string, std::string>(
                paired_device.address(), paired_device.name()));
        }
        bt_settings_listener_->pairedDevices(std::move(paired_list));
    } else {
        LogError("AdkIpc::btGetPairedDevicesResult no registered listener found");
    }
}

void AdkIpc::btDiscoverable(adk::msg::AdkMessage message) {
    auto dbus_args = adk::msg::oneof_id_to_dbus_args.at(message.adk_msg_case());
    std::string namespaceRcd = dbus_args.group;
    std::string propertyRcd = dbus_args.name;
    LogInfo("AdkIpc::btDiscoverable namespace: %s property: %s",
        namespaceRcd.c_str(), propertyRcd.c_str());
    if (bt_settings_listener_ != nullptr) {
        if (message.connectivity_bt_discoverable().status() == "true") {
            bt_settings_listener_->btDeviceDiscoverabilityStateChanged(true);
            LogInfo("AdkIpc::btDiscoverable true");
        } else if (message.connectivity_bt_discoverable().status() == "false") {
            bt_settings_listener_->btDeviceDiscoverabilityStateChanged(false);
            LogInfo("AdkIpc::btDiscoverable false");
        } else {
            LogError("AdkIpc::btDiscoverable invalid state received: %s",
                message.connectivity_bt_discoverable().status().c_str());
        }
    } else {
        LogError("AdkIpc::btDiscoverable no registered listener found");
    }
}

void AdkIpc::btAdapterState(adk::msg::AdkMessage message) {
    auto dbus_args = adk::msg::oneof_id_to_dbus_args.at(message.adk_msg_case());
    std::string namespaceRcd = dbus_args.group;
    std::string propertyRcd = dbus_args.name;
    LogInfo("AdkIpc::btAdapterState namespace: %s property: %s",
        namespaceRcd.c_str(), propertyRcd.c_str());
    if (bt_settings_listener_ != nullptr) {
        if (message.connectivity_bt_state().status() == "enabled") {
            bt_settings_listener_->btAdapterState(true);
            LogInfo("AdkIpc::btAdapterState enabled");
        } else if (message.connectivity_bt_state().status() == "disabled") {
            bt_settings_listener_->btAdapterState(false);
            LogInfo("AdkIpc::btAdapterState disabled");
        } else {
            LogError("AdkIpc::btAdapterState invalid state received: %s",
                message.connectivity_bt_state().status().c_str());
        }
    } else {
        LogError("AdkIpc::btAdapterState no registered listener found");
    }
}

void AdkIpc::voiceUIDbUpdated(adk::msg::AdkMessage message) {
    auto dbus_args = adk::msg::oneof_id_to_dbus_args.at(message.adk_msg_case());
    std::string namespaceRcd = dbus_args.group;
    std::string propertyRcd = dbus_args.name;
    LogInfo("AdkIpc::voiceUIDbUpdated namespace: %s property: %s",
        namespaceRcd.c_str(), propertyRcd.c_str());
    if (voiceui_settings_listener_ != nullptr) {
        voiceui_settings_listener_->voiceUIDbUpdated();
    } else {
        LogError("AdkIpc::voiceUIDbUpdated no registered listener found");
    }
}

void AdkIpc::authenticateAvs(adk::msg::AdkMessage message) {
    auto dbus_args = adk::msg::oneof_id_to_dbus_args.at(message.adk_msg_case());
    std::string namespaceRcd = dbus_args.group;
    std::string propertyRcd = dbus_args.name;
    LogInfo("AdkIpc::authenticateAvs namespace: %s property: %s",
        namespaceRcd.c_str(), propertyRcd.c_str());

    if (voiceui_settings_listener_ != nullptr) {
        std::string url;
        std::string code;
        url = message.voiceui_authenticate_avs().url();
        code = message.voiceui_authenticate_avs().code();
        voiceui_settings_listener_->authenticateAvs(url, code);

    } else {
        LogError("AdkIpc::authenticateAvs no registered listener found");
    }
}

void AdkIpc::avsOnBoardingError(adk::msg::AdkMessage message) {
    auto dbus_args = adk::msg::oneof_id_to_dbus_args.at(message.adk_msg_case());
    std::string namespace_rcd = dbus_args.group;
    std::string property_rcd = dbus_args.name;
    LogInfo("AdkIpc::avsOnBoardingError namespace: %s property: %s",
        namespace_rcd.c_str(), property_rcd.c_str());

    if (voiceui_settings_listener_ != nullptr) {
        std::string client, error;
        int reattempt = 0;  // time in seconds
        client = message.voiceui_avs_onboarding_error().client();
        error = message.voiceui_avs_onboarding_error().error();
        reattempt = message.voiceui_avs_onboarding_error().reattempt();
        voiceui_settings_listener_->avsOnBoardingError(client, error, reattempt);

    } else {
        LogError("AdkIpc::avsOnBoardingError no registered listener found");
    }
}

}  // namespace iotivity_iotsys
}  // namespace adk
