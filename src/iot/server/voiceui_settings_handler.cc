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

#include "iot/server/voiceui_settings_handler.h"

#include <sstream>

#include "adk_ipc/adk_ipc.h"
#include "iot/server/controller.h"
#include "iot/utils/helper.h"
#include "utils/log.h"

namespace adk {
namespace iotivity_iotsys {

#if defined(VOICEUI_CONFIG_FILENAME)
const char kConfigSettingsDatabaseFilePath[] = VOICEUI_CONFIG_FILENAME;
#else
const char kConfigSettingsDatabaseFilePath[] = "/data/adk.voiceui.db";
#endif

VoiceUISettingsHandler::VoiceUISettingsHandler(Controller* controller)
    : adk_ipc_(AdkIpc::getInstance()), controller_(controller) {
    config_ = adk::config::Config::Create(kConfigSettingsDatabaseFilePath);
    LogInfo("VoiceUISettingsHandler::VoiceUISettingsHandler");
    if (!config_) {
        LogError(
            "VoiceUISettingsHandler: Failed to initialize the VoiceUI config database: %s",
            kConfigSettingsDatabaseFilePath);
    }
    adk_ipc_->registerVoiceUISettingsListener(this);
}

std::tuple<OCEntityHandlerResult, OCRepresentation>
VoiceUISettingsHandler::getVoiceUISettings() {
    LogInfo("VoiceUISettingsHandler::getVoiceUISettings");

    VoiceUIServerAttr attr;
    OCRepresentation rep;
    bool enable_voice_ui;
    if (!config_->Read(&enable_voice_ui, "voiceui.framework.status.enabled")) {
        LogError("VoiceUIConfig::getVoiceUISettings EnableVoiceUI- Error Reading Database");
        return std::make_tuple(OC_EH_ERROR, rep);
    }
    attr.setEnableVoiceUI(enable_voice_ui);

    int no_of_voice_ui_clients = 0;
    if (!config_->Read(&no_of_voice_ui_clients,
            "voiceui.framework.num.of.fullclients")) {
        LogError("VoiceUIConfig::getVoiceUISettings NoOfFullClients- Error Reading Database");
        return std::make_tuple(OC_EH_ERROR, rep);
    }

    std::vector<VoiceUIClientServerAttr> voice_ui_clients;
    std::string name;
    std::string version;
    std::string key("voiceui.framework.fullclients.info.");
    for (auto i = no_of_voice_ui_clients - 1; i >= 0; i--) {
        if (!config_->Read(&name, key + std::to_string(i) + ".name")) {
            LogError("VoiceUIConfig::getVoiceUISettings ClientName- Error Reading Database");
            return std::make_tuple(OC_EH_ERROR, rep);
        }
        if (!config_->Read(&version, key + std::to_string(i) + ".version")) {
            LogError("VoiceUIConfig::getVoiceUISettings ClientVersion- Error Reading Database");
            return std::make_tuple(OC_EH_ERROR, rep);
        }

        VoiceUIClientServerAttr client_attr;
        client_attr.setName(name);
        client_attr.setVersion(version);
        voice_ui_clients.emplace_back(client_attr);
    }
    attr.setVoiceUIClients(voice_ui_clients);

    bool enable_avs;
    if (!config_->Read(&enable_avs, "voiceui.avs.enabled")) {
        LogError("VoiceUIConfig::getVoiceUISettings EnableAVS- Error Reading Database");
       return std::make_tuple(OC_EH_ERROR, rep);
    }
    attr.setEnableAVS(enable_avs);

    bool enable_cortana;
    if (!config_->Read(&enable_cortana, "voiceui.cortana.enabled")) {
        LogError("VoiceUIConfig::getVoiceUISettings EnableCortana- Error Reading Database");
        return std::make_tuple(OC_EH_ERROR, rep);
    }
    attr.setEnableCortana(enable_cortana);

    bool enable_gva;
    if (!config_->Read(&enable_gva, "voiceui.gva.enabled")) {
        LogError("VoiceUIConfig::getVoiceUISettings EnableGVA- Error Reading Database");
        return std::make_tuple(OC_EH_ERROR, rep);
    }
    attr.setEnableGVA(enable_gva);

    bool enable_modular;
    if (!config_->Read(&enable_modular, "voiceui.modular.enabled")) {
        LogError("VoiceUIConfig::getVoiceUISettings EnableModular- Error Reading Database");
        return std::make_tuple(OC_EH_ERROR, rep);
    }
    attr.setEnableModular(enable_modular);

    std::string default_voice_ui_client;
    if (!config_->Read(&default_voice_ui_client, "voiceui.framework.default.client")) {
        return std::make_tuple(OC_EH_ERROR, rep);
        LogError("VoiceUIConfig::getVoiceUISettings DefaultVoiceUIClient- Error Reading Database");
    }
    attr.setDefaultVoiceUIClient(default_voice_ui_client);

    std::string avs_locale;
    if (!config_->Read(&avs_locale, "voiceui.avs.locale")) {
        LogError("VoiceUIConfig::getVoiceUISettings AVSLocale- Error Reading Database");
        return std::make_tuple(OC_EH_ERROR, rep);
    }
    attr.setAVSLocale(avs_locale);

    std::string avs_credential_file;
    if (!config_->Read(&avs_credential_file, "voiceui.avs.credentialfile")) {
        LogError("VoiceUIConfig::getVoiceUISettings AVSCredentialFile- Error Reading Database");
        return std::make_tuple(OC_EH_ERROR, rep);
    }
    attr.setAVSCredentialFile(avs_credential_file);

    bool avs_onboarded;
    if (!config_->Read(&avs_onboarded, "voiceui.avs.onboarded")) {
        LogError("VoiceUIConfig::getVoiceUISettings AVSOnboarded- Error Reading Database");
        return std::make_tuple(OC_EH_ERROR, rep);
    }
    attr.setAVSOnboarded(avs_onboarded);

    std::string modular_client_alert_file;
    if (!config_->Read(&modular_client_alert_file, "voiceui.modular.alertfile")) {
        LogError("VoiceUIConfig::getVoiceUISettings ModularClientAlertFile- Error Reading Database");
        return std::make_tuple(OC_EH_ERROR, rep);
    }
    attr.setModularClientAlertFile(modular_client_alert_file);

    std::vector<std::string> modular_client_languages;
    std::string mc_languages;
    if (!config_->Read(&mc_languages, "voiceui.modular.language.list")) {
        LogError("VoiceUIConfig::getVoiceUISettings ModularClientLanguages - Error Reading Database");
        return std::make_tuple(OC_EH_ERROR, rep);
    }
    split(mc_languages, ',', &modular_client_languages);
    attr.setModularClientLanguages(modular_client_languages);

    std::string selected_modular_client_language;
    if (!config_->Read(&selected_modular_client_language, "voiceui.modular.language.selected")) {
        LogError("VoiceUIConfig::getVoiceUISettings SelectedModularClientLanguage - Error Reading Database");
        return std::make_tuple(OC_EH_ERROR, rep);
    }
    attr.setSelectedModularClientLanguage(selected_modular_client_language);

    std::vector<std::string> asr_providers;
    std::string asr_providers_list;
    if (!config_->Read(&asr_providers_list, "voiceui.modular.asrprovider.list")) {
        LogError("VoiceUIConfig::getVoiceUISettings ASRProviderList - Error Reading Database");
        return std::make_tuple(OC_EH_ERROR, rep);
    }
    split(asr_providers_list, ',', &asr_providers);
    attr.setASRProviders(asr_providers);

    std::string selected_asr_provider;
    if (!config_->Read(&selected_asr_provider, "voiceui.modular.asrprovider.selected")) {
        LogError("VoiceUIConfig::getVoiceUISettings ASRProvider - Error Reading Database");
        return std::make_tuple(OC_EH_ERROR, rep);
    }
    attr.setSelectedASRProvider(selected_asr_provider);

    std::vector<std::string> nlu_providers;
    std::string nlu_providers_list;
    if (!config_->Read(&nlu_providers_list, "voiceui.modular.nluprovider.list")) {
        LogError("VoiceUIConfig::getVoiceUISettings NLUProviderList - Error Reading Database");
        return std::make_tuple(OC_EH_ERROR, rep);
    }
    split(nlu_providers_list, ',', &nlu_providers);
    attr.setNLUProviders(nlu_providers);

    std::string selected_nlu_provider;
    if (!config_->Read(&selected_nlu_provider, "voiceui.modular.nluprovider.selected")) {
        LogError("VoiceUIConfig::getVoiceUISettings SelectedNLUProvider - Error Reading Database");
        return std::make_tuple(OC_EH_ERROR, rep);
    }
    attr.setSelectedNLUProvider(selected_nlu_provider);

    std::vector<std::string> tts_providers;
    std::string tts_providers_list;
    if (!config_->Read(&tts_providers_list, "voiceui.modular.ttsprovider.list")) {
        LogError("VoiceUIConfig::getVoiceUISettings TTSProviderList - Error Reading Database");
        return std::make_tuple(OC_EH_ERROR, rep);
    }
    split(tts_providers_list, ',', &tts_providers);
    attr.setTTSProviders(tts_providers);

    std::string selected_tts_provider;
    if (!config_->Read(&selected_tts_provider, "voiceui.modular.ttsprovider.selected")) {
        LogError("VoiceUIConfig::getVoiceUISettings SelectedTTSProvider - Error Reading Database");
        return std::make_tuple(OC_EH_ERROR, rep);
    }
    attr.setSelectedTTSProvider(selected_tts_provider);

    return std::make_tuple(OC_EH_OK, attr.pack());
}

OCEntityHandlerResult VoiceUISettingsHandler::postVoiceUISettings(VoiceUIServerAttr attr) {
    LogInfo("VoiceUISettingsHandler::postVoiceUISettings");
    std::unordered_set<std::string> unpacked = attr.unpackedAttributes();
    if (unpacked.find(std::string(kEnableVoiceUI)) != unpacked.end()) {
        if (!adk_ipc_->enableVoiceUI(attr.getEnableVoiceUI())) {
            return OC_EH_ERROR;
        }
    }

    if (unpacked.find(std::string(kDefaultVoiceUIClient)) != unpacked.end()) {
        std::string default_client{attr.getDefaultVoiceUIClient()};
        if (default_client.empty()) {
            LogError("INVALID REQUEST");
            return OC_EH_BAD_REQ;
        }
        if (!adk_ipc_->setDefaultVoiceUIClient(default_client)) {
             return OC_EH_ERROR;
        }
    }

    if (unpacked.find(std::string(kAVSLocale)) != unpacked.end()) {
        std::string avs_locale = attr.getAVSLocale();
        if (avs_locale.empty()) {
            LogError("INVALID REQUEST");
            return OC_EH_BAD_REQ;
        }
        if (!adk_ipc_->setAvsLocale(avs_locale)) {
            return OC_EH_ERROR;
        }
    }

    if (unpacked.find(std::string(kModularClientAlertFile)) != unpacked.end()) {
        std::string modular_client_alert_file = attr.getModularClientAlertFile();
        if (modular_client_alert_file.empty()) {
            LogError("INVALID REQUEST");
            return OC_EH_BAD_REQ;
        }
        if (!adk_ipc_->setModularClientAlertFile(modular_client_alert_file)) {
            return OC_EH_ERROR;
        }
    }

    if (unpacked.find(std::string(kSelectedModularClientLanguage)) != unpacked.end()) {
        std::string modular_client_language = attr.getSelectedModularClientLanguage();
        if (modular_client_language.empty()) {
            LogError("INVALID REQUEST");
            return OC_EH_BAD_REQ;
        }
        if (!adk_ipc_->setModularClientLanguage(modular_client_language)) {
            return OC_EH_ERROR;
        }
    }

    if (unpacked.find(std::string(kSelectedASRProvider)) != unpacked.end()) {
        std::string asr_provider = attr.getSelectedASRProvider();
        if (asr_provider.empty()) {
            LogError("INVALID REQUEST");
            return OC_EH_BAD_REQ;
        }
        if (!adk_ipc_->setSelectedASRProvider(asr_provider)) {
            return OC_EH_ERROR;
        }
    }

    if (unpacked.find(std::string(kSelectedNLUProvider)) != unpacked.end()) {
        std::string nlu_provider = attr.getSelectedNLUProvider();
        if (nlu_provider.empty()) {
            LogError("INVALID REQUEST");
            return OC_EH_BAD_REQ;
        }
        if (!adk_ipc_->setSelectedTTSProvider(nlu_provider)) {
            return OC_EH_ERROR;
        }
    }

    if (unpacked.find(std::string(kSelectedTTSProvider)) != unpacked.end()) {
        std::string tts_provider = attr.getSelectedTTSProvider();
        if (tts_provider.empty()) {
            LogError("INVALID REQUEST");
            return OC_EH_BAD_REQ;
        }
        if (!adk_ipc_->setSelectedNLUProvider(tts_provider)) {
            return OC_EH_ERROR;
        }
    }

    return OC_EH_OK;
}

OCEntityHandlerResult VoiceUISettingsHandler::enableVoiceUIClient(SelectClientInServerAttr attr) {
    LogInfo("VoiceUISettingsHandler::enableVoiceUIClient");
    std::unordered_set<std::string> unpacked = attr.unpackedAttributes();
    if ((unpacked.find(std::string(kClient)) == unpacked.end()) || (unpacked.find(std::string(kEnable)) == unpacked.end())) {
        LogError("INVALID REQUEST");
        return OC_EH_BAD_REQ;
    }
    std::string client = attr.getClient();
    bool enable = attr.getEnable();
    if (client.empty()) {
        return OC_EH_BAD_REQ;
    }
    if (!adk_ipc_->enableVoiceUIClient(client, enable)) {
        return OC_EH_ERROR;
    }

    return OC_EH_OK;
}

OCEntityHandlerResult VoiceUISettingsHandler::startAVSOnboarding() {
    LogInfo("VoiceUISettingsHandler::startAVSOnboarding");
    std::string avs{"AVS"};
    if (!adk_ipc_->startOnboarding(avs)) {
        return OC_EH_ERROR;
    }

    return OC_EH_OK;
}

void VoiceUISettingsHandler::voiceUIDbUpdated() {
    LogInfo("VoiceUISettingsHandler::voiceUIDbUpdated");
    OCRepresentation rep;
    OCEntityHandlerResult result;
    std::tie(result, rep) = getVoiceUISettings();
    controller_->notifyVoiceUISettings(rep);
}

void VoiceUISettingsHandler::authenticateAvs(std::string url,
    std::string code) {
    LogInfo("VoiceUISettingsHandler::authenticateAvs");

    VoiceUIServerAttr vui_server_attr;
    AuthenticateAVSServerAttr attr;
    attr.setUrl(url);
    attr.setCode(code);
    vui_server_attr.setAuthenticateAVS(attr);
    controller_->notifyVoiceUISettings(vui_server_attr.pack());
}

void VoiceUISettingsHandler::avsOnBoardingError(std::string client,
    std::string error,
    int reattempt_sec) {
    LogInfo("VoiceUISettingsHandler::avsOnBoardingError");
    VoiceUIServerAttr vui_server_attr;
    AVSOnboardingErrorServerAttr attr;
    attr.setClient(client);
    attr.setError((error == "timedout")
            ? AVSOnboardingErrorServerAttr::Error::kTimedout
            : AVSOnboardingErrorServerAttr::Error::kUnknown);
    attr.setReattempt(reattempt_sec);
    vui_server_attr.setAVSOnboardingError(attr);
    controller_->notifyVoiceUISettings(vui_server_attr.pack());
}

void VoiceUISettingsHandler::avsOnboardingSuccess(bool status) {
    LogInfo("VoiceUISettingsHandler::avsOnboardingSuccess");
    VoiceUIServerAttr attr;
    attr.setAVSOnboarded(status);
    controller_->notifyVoiceUISettings(attr.pack());
}

}  // namespace iotivity_iotsys
}  // namespace adk
