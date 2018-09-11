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

#ifndef SRC_ADK_IPC_ADK_IPC_H_
#define SRC_ADK_IPC_ADK_IPC_H_

#include <memory>

#include <adk/ipc/serviceemitter.h>
#include <adk/ipc/servicelistener.h>

#include "iot/server/bluetooth_settings_listener.h"
#include "iot/server/controller.h"
#include "iot/server/network_settings_listener.h"
#include "iot/server/system_settings_listener.h"
#include "iot/server/voiceui_settings_listener.h"

namespace adk {
namespace iotivity_iotsys {

class AdkIpc : public adk::ipc::Listener, public adk::ipc::Emitter {
 public:
    AdkIpc(const AdkIpc&) = delete;
    AdkIpc& operator=(const AdkIpc&) = delete;

    static AdkIpc* getInstance();

    bool LaunchConnection() override;

    void registerSystemSettingsListener(SystemSettingsListener* listener);
    void registerNetworkSettingsListener(NetworkSettingsListener* listener);
    void registerBluetoothSettingsListener(BluetoothSettingsListener* listener);
    void registerVoiceUISettingsListener(VoiceUISettingsListener* listener);

    // System settings
    bool deviceFriendlyNameChanged(const std::string& device_friendly_name);

    // VoiceUI settings
    bool enableVoiceUI(bool enable);
    bool setDefaultVoiceUIClient(const std::string& client);
    bool setAvsLocale(const std::string& locale);

    bool setModularClientAlertFile(const std::string& path);

    bool setModularClientLanguage(const std::string& lang);
    bool setSelectedASRProvider(const std::string& asrProvider);
    bool setSelectedTTSProvider(const std::string& ttsProvider);
    bool setSelectedNLUProvider(const std::string& nluProvider);

    bool enableVoiceUIClient(const std::string& client, bool enable);
    bool startOnboarding(const std::string& client);

    // Bluetooth settings
    bool enableBt(bool enable);
    bool startBtScan();
    bool stopBtScan();
    bool pairBtDevice(const std::string& address);
    bool unpairBtDevice(const std::string& address);
    bool getPairedBtDevices();
    bool connectBtDevice(const std::string& address);
    bool disconnectBtDevice(const std::string& address);
    bool clearPairedBtDevices();
    bool enterBtDiscoveryMode(int timeoutSecs);
    bool getBtAdapterState();
    bool cancelBtDiscoveryMode();

 private:
    AdkIpc();

    // ipc signal listeners, each property has a listener
    void wifiConnected(AdkMessageSignalPayload message);
    void wifiDisconnected(AdkMessageSignalPayload message);

    void btAdapterEnabled(AdkMessageSignalPayload message);
    void btAdapterDisabled(AdkMessageSignalPayload message);
    void btDeviceConnected(AdkMessageSignalPayload message);
    void btDeviceDisconnected(AdkMessageSignalPayload message);
    void btScanResult(AdkMessageSignalPayload message);
    void btScanStopped(AdkMessageSignalPayload message);
    void btErrorResponse(AdkMessageSignalPayload message);
    void btDevicePaired(AdkMessageSignalPayload message);
    void btDeviceUnpaired(AdkMessageSignalPayload message);
    void btPairedListCleared(AdkMessageSignalPayload message);
    void btGetPairedDevicesResult(AdkMessageSignalPayload message);
    void btDiscoverable(AdkMessageSignalPayload message);
    void btAdapterState(AdkMessageSignalPayload message);

    void voiceUIDbUpdated(AdkMessageSignalPayload message);
    void avsOnBoardingError(AdkMessageSignalPayload message);
    void authenticateAvs(AdkMessageSignalPayload message);
    void avsOnboardingSuccess(AdkMessageSignalPayload message);

    bool StartSignalListeners() override;
    bool StartServerService() override;

    // listeners
    BluetoothSettingsListener* bt_settings_listener_{nullptr};
    NetworkSettingsListener* network_settings_listener_{nullptr};
    VoiceUISettingsListener* voiceui_settings_listener_{nullptr};
    SystemSettingsListener* system_settings_listener_{nullptr};
};
}  // namespace iotivity_iotsys
}  // namespace adk
#endif  // SRC_ADK_IPC_ADK_IPC_H_
