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

#include "iot/server/voiceui_settings_handler.h"

#include <sstream>

#include "adk/log.h"
#include "adk_ipc/adk_ipc.h"
#include "iot/server/controller.h"
#include "iot/utils/helper.h"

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
    ADK_LOG_INFO("VoiceUISettingsHandler::VoiceUISettingsHandler");
    if (!config_) {
        ADK_LOG_ERROR(
            "VoiceUISettingsHandler: Failed to initialize the VoiceUI config database: %s",
            kConfigSettingsDatabaseFilePath);
    }
    adk_ipc_->registerVoiceUISettingsListener(this);
}

std::tuple<OCEntityHandlerResult, OCRepresentation>
VoiceUISettingsHandler::getVoiceUISettings() {
    ADK_LOG_INFO("VoiceUISettingsHandler::getVoiceUISettings");

    VoiceUIServerAttr attr;
    OCRepresentation rep;

    bool enable_voiceui;
    if (config_->Read(&enable_voiceui, "voiceui.ffv.status.enabled")) {
        attr.setEnableVoiceUI(enable_voiceui);
    }

    std::vector<VoiceUIClientServerAttr> voiceui_clients = getVoiceUIClients();
    if (!voiceui_clients.empty()) {
        attr.setVoiceUIClients(voiceui_clients);
    }

    std::string default_voice_ui_client;
    if (config_->Read(&default_voice_ui_client, "voiceui.ffv.default.client")) {
        attr.setDefaultVoiceUIClient(default_voice_ui_client);
    }

    // TODO(Shravya): Remove this hardcoding when config read for enum is available
    std::vector<std::string> avs_locale_list{"en-US", "en-GB", "de-DE", "en-IN", "en-CA", "ja-JP", "en-AU", "fr-FR"};
    attr.setAVSLocaleList(avs_locale_list);

    // TODO(Shravya): Enable this when config supports reading an enum and remove the lists hard coding
    /*
    std::string avs_locales;
    if (!config_->Read(&avs_locales, "voiceui.avs.locale.list")) {
        ADK_LOG_ERROR("VoiceUISettingsHandler::getVoiceUISettings AVSLocaleList - Error Reading Database");
        return std::make_tuple(OC_EH_ERROR, rep);
    }
    avs_locale_list = split(avs_locales, ',');
    */
    attr.setAVSLocaleList(avs_locale_list);

    std::string avs_locale;
    if (config_->Read(&avs_locale, "voiceui.avs.locale")) {
        attr.setAVSLocale(avs_locale);
    }

    std::string avs_credential_file;
    if (config_->Read(&avs_credential_file, "voiceui.avs.credentialfile")) {
        attr.setAVSCredentialFile(avs_credential_file);
    }

    bool avs_onboarded;
    if (config_->Read(&avs_onboarded, "voiceui.avs.onboarded")) {
        attr.setAVSOnboarded(avs_onboarded);
    }

    // TODO(Shravya): Enable this when relevant modular fields are available
    /*
    std::vector<std::string> modular_client_languages;
    std::string mc_languages;
    if (!config_->Read(&mc_languages, "voiceui.modular.language.list")) {
        ADK_LOG_ERROR("VoiceUIConfig::getVoiceUISettings ModularClientLanguages - Error Reading Database");
        return std::make_tuple(OC_EH_ERROR, rep);
    }
    modular_client_languages = split(mc_languages, ',');
    attr.setModularClientLanguages(modular_client_languages);

    std::string selected_modular_client_language;
    if (!config_->Read(&selected_modular_client_language, "voiceui.modular.language.selected")) {
        ADK_LOG_ERROR("VoiceUIConfig::getVoiceUISettings SelectedModularClientLanguage - Error Reading Database");
        return std::make_tuple(OC_EH_ERROR, rep);
    }
    attr.setSelectedModularClientLanguage(selected_modular_client_language);

    std::vector<std::string> asr_providers;
    std::string asr_providers_list;
    if (!config_->Read(&asr_providers_list, "voiceui.modular.asrprovider.list")) {
        ADK_LOG_ERROR("VoiceUIConfig::getVoiceUISettings ASRProviderList - Error Reading Database");
        return std::make_tuple(OC_EH_ERROR, rep);
    }
    asr_providers = split(asr_providers_list, ',');
    attr.setASRProviders(asr_providers);

    std::vector<std::string> nlu_providers;
    std::string nlu_providers_list;
    if (!config_->Read(&nlu_providers_list, "voiceui.modular.nluprovider.list")) {
        ADK_LOG_ERROR("VoiceUIConfig::getVoiceUISettings NLUProviderList - Error Reading Database");
        return std::make_tuple(OC_EH_ERROR, rep);
    }
    nlu_providers = split(nlu_providers_list, ',');
    attr.setNLUProviders(nlu_providers);

    std::vector<std::string> tts_providers;
    std::string tts_providers_list;
    if (!config_->Read(&tts_providers_list, "voiceui.modular.ttsprovider.list")) {
        ADK_LOG_ERROR("VoiceUIConfig::getVoiceUISettings TTSProviderList - Error Reading Database");
        return std::make_tuple(OC_EH_ERROR, rep);
    }
    tts_providers = split(tts_providers_list, ',');
    attr.setTTSProviders(tts_providers);
    */

    // TODO(Shravya): Remove this hardcoding when config read for enum is available
    std::vector<std::string> asr_providers{"none", "QTI Local ASR"};
    attr.setASRProviders(asr_providers);

    std::vector<std::string> nlu_providers{"none"};
    attr.setNLUProviders(nlu_providers);

    std::vector<std::string> tts_providers{"none", "local files"};
    attr.setTTSProviders(tts_providers);

    std::string selected_asr_provider;
    if (config_->Read(&selected_asr_provider, "voiceui.modular.asrprovider.selected")) {
        attr.setSelectedASRProvider(selected_asr_provider);
    }

    std::string selected_nlu_provider;
    if (config_->Read(&selected_nlu_provider, "voiceui.modular.nluprovider.selected")) {
        attr.setSelectedNLUProvider(selected_nlu_provider);
    }

    std::string selected_tts_provider;
    if (config_->Read(&selected_tts_provider, "voiceui.modular.ttsprovider.selected")) {
        attr.setSelectedTTSProvider(selected_tts_provider);
    }
    return std::make_tuple(OC_EH_OK, attr.pack());
}

std::vector<VoiceUIClientServerAttr> VoiceUISettingsHandler::getVoiceUIClients() {
    ADK_LOG_INFO("VoiceUISettingsHandler::getVoiceUIClients");

    std::vector<VoiceUIClientServerAttr> voiceui_clients;
    VoiceUIClientServerAttr client_attr;

    // TODO(Shravya): Remove the hardcoding when config read for enum is available
    bool enable_client = false;
    // check AVS support
    if (config_->Read(&enable_client, "voiceui.avs.enabled")) {
        if (enable_client) {
            client_attr.setName("AVS");
            client_attr.setVersion("1.10");
            bool wakeword_status;
            if (config_->Read(&wakeword_status, "voiceui.avs.wakeword")) {
                client_attr.setWakewordStatus(wakeword_status);
            }
            voiceui_clients.emplace_back(client_attr);
            enable_client = false;
        }
    }
    // check GVA support
    if (config_->Read(&enable_client, "voiceui.gva.enabled")) {
        if (enable_client) {
            client_attr.setName("GVA");
            client_attr.setVersion("0.1");
            bool wakeword_status;
            if (config_->Read(&wakeword_status, "voiceui.gva.wakeword")) {
                client_attr.setWakewordStatus(wakeword_status);
            }
            voiceui_clients.emplace_back(client_attr);
            enable_client = false;
        }
    }
    // check cortana support
    if (config_->Read(&enable_client, "voiceui.cortana.enabled")) {
        if (enable_client) {
            client_attr.setName("CORTANA");
            client_attr.setVersion("3.0");
            bool wakeword_status;
            if (config_->Read(&wakeword_status, "voiceui.cortana.wakeword")) {
                client_attr.setWakewordStatus(wakeword_status);
            }
            voiceui_clients.emplace_back(client_attr);
            enable_client = false;
        }
    }
    // check modular client support
    if (config_->Read(&enable_client, "voiceui.modular.enabled")) {
        if (enable_client) {
            client_attr.setName("MODULAR");
            client_attr.setVersion("1.0");
            bool wakeword_status;
            if (config_->Read(&wakeword_status, "voiceui.modular.wakeword")) {
                client_attr.setWakewordStatus(wakeword_status);
            }
            voiceui_clients.emplace_back(client_attr);
            enable_client = false;
        }
    }
    return voiceui_clients;
}

OCEntityHandlerResult VoiceUISettingsHandler::postVoiceUISettings(VoiceUIServerAttr attr) {
    ADK_LOG_INFO("VoiceUISettingsHandler::postVoiceUISettings");
    std::unordered_set<std::string> unpacked = attr.unpackedAttributes();

    if (unpacked.find(std::string(kDefaultVoiceUIClient)) != unpacked.end()) {
        std::string default_client{attr.getDefaultVoiceUIClient()};
        if (default_client.empty()) {
            ADK_LOG_ERROR("INVALID REQUEST");
            return OC_EH_BAD_REQ;
        }
        if (!adk_ipc_->setDefaultVoiceUIClient(default_client)) {
            return OC_EH_ERROR;
        }
    }

    if (unpacked.find(std::string(kAVSLocale)) != unpacked.end()) {
        std::string avs_locale = attr.getAVSLocale();
        if (avs_locale.empty()) {
            ADK_LOG_ERROR("INVALID REQUEST");
            return OC_EH_BAD_REQ;
        }
        if (!adk_ipc_->setAvsLocale(avs_locale)) {
            return OC_EH_ERROR;
        }
    }

    // TODO(Shravya): Enable when modular client languages is available
    /*
    if (unpacked.find(std::string(kSelectedModularClientLanguage)) != unpacked.end()) {
        std::string modular_client_language = attr.getSelectedModularClientLanguage();
        if (modular_client_language.empty()) {
            ADK_LOG_ERROR("INVALID REQUEST");
            return OC_EH_BAD_REQ;
        }
        if (!adk_ipc_->setModularClientLanguage(modular_client_language)) {
            return OC_EH_ERROR;
        }
    }
    */

    if (unpacked.find(std::string(kSelectedASRProvider)) != unpacked.end()) {
        std::string asr_provider = attr.getSelectedASRProvider();
        if (asr_provider.empty()) {
            ADK_LOG_ERROR("INVALID REQUEST");
            return OC_EH_BAD_REQ;
        }
        if (!adk_ipc_->setSelectedASRProvider(asr_provider)) {
            return OC_EH_ERROR;
        }
    }

    if (unpacked.find(std::string(kSelectedNLUProvider)) != unpacked.end()) {
        std::string nlu_provider = attr.getSelectedNLUProvider();
        if (nlu_provider.empty()) {
            ADK_LOG_ERROR("INVALID REQUEST");
            return OC_EH_BAD_REQ;
        }
        if (!adk_ipc_->setSelectedTTSProvider(nlu_provider)) {
            return OC_EH_ERROR;
        }
    }

    if (unpacked.find(std::string(kSelectedTTSProvider)) != unpacked.end()) {
        std::string tts_provider = attr.getSelectedTTSProvider();
        if (tts_provider.empty()) {
            ADK_LOG_ERROR("INVALID REQUEST");
            return OC_EH_BAD_REQ;
        }
        if (!adk_ipc_->setSelectedNLUProvider(tts_provider)) {
            return OC_EH_ERROR;
        }
    }

    return OC_EH_OK;
}

OCEntityHandlerResult VoiceUISettingsHandler::enableVoiceUIClient(SelectClientInServerAttr attr) {
    ADK_LOG_INFO("VoiceUISettingsHandler::enableVoiceUIClient");

    std::unordered_set<std::string> unpacked = attr.unpackedAttributes();
    if ((unpacked.find(std::string(kClient)) == unpacked.end()) || (unpacked.find(std::string(kWakewordStatus)) == unpacked.end())) {
        ADK_LOG_ERROR("INVALID REQUEST");
        return OC_EH_BAD_REQ;
    }
    std::string client = attr.getClient();
    bool wakeword_status = attr.getWakewordStatus();
    if (client.empty()) {
        return OC_EH_BAD_REQ;
    }
    if (!adk_ipc_->enableVoiceUIClient(client, wakeword_status)) {
        return OC_EH_ERROR;
    }

    return OC_EH_OK;
}

OCEntityHandlerResult VoiceUISettingsHandler::startAVSOnboarding() {
    ADK_LOG_INFO("VoiceUISettingsHandler::startAVSOnboarding");

    if (!adk_ipc_->startOnboarding("AVS")) {
        return OC_EH_ERROR;
    }

    return OC_EH_OK;
}

void VoiceUISettingsHandler::voiceUIDbUpdated() {
    ADK_LOG_INFO("VoiceUISettingsHandler::voiceUIDbUpdated");
    OCRepresentation rep;
    OCEntityHandlerResult result;
    std::tie(result, rep) = getVoiceUISettings();
    controller_->notifyVoiceUISettings(rep);
}

void VoiceUISettingsHandler::authenticateAvs(std::string url,
    std::string code) {
    ADK_LOG_INFO("VoiceUISettingsHandler::authenticateAvs");

    VoiceUIServerAttr vui_server_attr;
    AuthenticateAVSServerAttr attr;
    attr.setUrl(url);
    attr.setCode(code);
    vui_server_attr.setAuthenticateAVS(attr);
    controller_->notifyVoiceUISettings(vui_server_attr.pack());
}

void VoiceUISettingsHandler::avsOnboardingError(std::string client,
    std::string error,
    int reattempt_sec) {
    ADK_LOG_INFO("VoiceUISettingsHandler::avsOnboardingError");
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

}  // namespace iotivity_iotsys
}  // namespace adk
