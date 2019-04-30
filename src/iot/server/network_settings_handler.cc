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

#include "iot/server/network_settings_handler.h"

#include <arpa/inet.h>
#include <ifaddrs.h>
#include <linux/wireless.h>
#include <sys/ioctl.h>
#include <fstream>

#include "adk/log.h"
#include "adk_ipc/adk_ipc.h"
#include "iot/server/controller.h"

namespace adk {
namespace iotivity_iotsys {

NetworkSettingsHandler::NetworkSettingsHandler(Controller* controller)
    : adk_ipc_(AdkIpc::getInstance()), controller_(controller) {
    ADK_LOG_INFO("NetworkSettingsHandler::NetworkSettingsHandler");
    adk_ipc_->registerNetworkSettingsListener(this);
}

std::tuple<OCEntityHandlerResult, OCRepresentation> NetworkSettingsHandler::getNetworkSettings() {
    ADK_LOG_INFO("NetworkSettingsHandler::getNetworkSettings");

    AccessPointServerAttr access_point_attr;
    NetworkInterfaceServerAttr eth_adapter_attr = {};
    NetworkInterfaceServerAttr wifi_adapter_attr = {};
    NetworkServerAttr attr;

    OCEntityHandlerResult result = OC_EH_ERROR;
    OCRepresentation rep = {};
    std::tie(eth_adapter_attr, wifi_adapter_attr, result) = getNetworkInfo();
    if (result != OC_EH_OK) {
        ADK_LOG_ERROR("NetworkSettingsHandler::getNetworkSettings Unable to get Network information");
        return std::make_tuple(result, rep);
    }

    std::string ssid = access_point_.ssid;
    if (!ssid.empty()) {
        access_point_attr.setSSID(ssid);
        access_point_attr.setRSSI(std::to_string(access_point_.rssi));
        attr.setAccessPoint(access_point_attr);
    }

    attr.setEthernetAdapter(eth_adapter_attr);
    attr.setWifiAdapter(wifi_adapter_attr);

    return std::make_tuple(result, attr.pack());
}

std::tuple<NetworkInterfaceServerAttr, NetworkInterfaceServerAttr, OCEntityHandlerResult>
NetworkSettingsHandler::getNetworkInfo() {
    ADK_LOG_INFO("NetworkSettingsHandler::getNetworkInfo");

    NetworkInterfaceServerAttr eth_adapter_attr;
    NetworkInterfaceServerAttr wifi_adapter_attr;
    eth_adapter_attr = {};
    wifi_adapter_attr = {};
    OCEntityHandlerResult result = OC_EH_ERROR;
    struct ifaddrs *addrs, *tmp;

    if (getifaddrs(&addrs) == -1) {
        ADK_LOG_ERROR("NetworkSettingsHandler::getNetworkInfo coudln't get interface addresses");
        return std::make_tuple(eth_adapter_attr, wifi_adapter_attr, result);
    }

    tmp = addrs;

    while (tmp != nullptr) {
        if ((tmp->ifa_addr != nullptr) && (tmp->ifa_addr->sa_family == AF_INET)) {
            std::string iface(tmp->ifa_name);

            if (iface == "lo") {  // skip loopback interface
                tmp = tmp->ifa_next;
                continue;
            } else if (iface.compare("eth0") == 0) {
                char ip_address[INET_ADDRSTRLEN];
                struct sockaddr_in* ipv4_addr;
                ipv4_addr = reinterpret_cast<struct sockaddr_in*>(tmp->ifa_addr);
                inet_ntop(AF_INET, &ipv4_addr->sin_addr, ip_address, INET_ADDRSTRLEN);
                if (ip_address != nullptr) {
                    eth_adapter_attr.setIPAddress(std::string(ip_address));
                }
                std::string mac_address = getMACAddress(iface);
                if (!mac_address.empty()) {
                    eth_adapter_attr.setMacAddress(mac_address);
                }
                eth_adapter_attr.setConnectedState(ip_address != nullptr);
                result = OC_EH_OK;
            } else if (iface.compare("wlan0") == 0) {
                char ip_address[INET_ADDRSTRLEN];
                struct sockaddr_in* ipv4_addr;
                ipv4_addr = reinterpret_cast<struct sockaddr_in*>(tmp->ifa_addr);
                inet_ntop(AF_INET, &ipv4_addr->sin_addr, ip_address, INET_ADDRSTRLEN);
                if (ip_address != nullptr) {
                    wifi_adapter_attr.setIPAddress(std::string(ip_address));
                }
                std::string mac_address = getMACAddress(iface);
                if (!mac_address.empty()) {
                    wifi_adapter_attr.setMacAddress(mac_address);
                }
                wifi_adapter_attr.setConnectedState(ip_address != nullptr);
                result = OC_EH_OK;
            } else {
                ADK_LOG_ERROR("NetworkSettingsHandler::getNetworkInfo invalid interface: %s", iface.c_str());
            }
        }
        tmp = tmp->ifa_next;
    }
    freeifaddrs(addrs);
    return std::make_tuple(eth_adapter_attr, wifi_adapter_attr, result);
}

std::string NetworkSettingsHandler::getMACAddress(const std::string& iface) {
    ADK_LOG_INFO("NetworkSettingsHandler::getMACAddress");
    std::string filename = "/sys/class/net/";
    filename += iface;
    filename += "/address";

    std::ifstream in_file(filename, std::ios::binary);
    if (in_file.is_open()) {
        std::string mac_address;
        getline(in_file, mac_address);
        in_file.close();
        return mac_address;
    }
    ADK_LOG_ERROR("NetworkSettingsHandler::getMACAddress unable to open address file : %s", filename.c_str());
    return {};
}

void NetworkSettingsHandler::wifiConnected(std::string ssid, int32_t rssi) {
    ADK_LOG_INFO("NetworkSettingsHandler::wifiConnected");
    OCRepresentation rep = {};
    OCEntityHandlerResult result = OC_EH_ERROR;
    access_point_.ssid = ssid;
    access_point_.rssi = rssi;

    std::tie(result, rep) = getNetworkSettings();
    controller_->notifyNetworkSettings(rep);
}

void NetworkSettingsHandler::getSSIDAndRSSI(const std::string& iface) {
    ADK_LOG_INFO("NetworkSettingsHandler::getSSIDAndRSSI interface %s", iface.c_str());
    int sockfd;
    char* id;
    id = new char[IW_ESSID_MAX_SIZE + 1];

    struct iwreq wreq;
    memset(&wreq, 0, sizeof(struct iwreq));
    wreq.u.essid.length = IW_ESSID_MAX_SIZE + 1;

    snprintf(wreq.ifr_name, iface.size() + 1, "%s", iface.c_str());

    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) == -1) {
        ADK_LOG_ERROR("getSSIDAndRSSI Cannot open socket errno = %d, err desp: %s", errno, strerror(errno));

        return;
    }

    wreq.u.essid.pointer = id;
    if (ioctl(sockfd, SIOCGIWESSID, &wreq) == -1) {
        ADK_LOG_ERROR("getSSIDAndRSSI Get ESSID ioctl failed errno = %d, err descp: %s", errno, strerror(errno));
        close(sockfd);
        return;
    }

    char *ssid;
    ssid = static_cast<char *>(wreq.u.essid.pointer);
    access_point_.ssid = *ssid;

    // get rssi
    wreq.u.data.pointer = static_cast<iw_statistics*>(malloc(sizeof(iw_statistics)));
    wreq.u.data.length = sizeof(iw_statistics);

    if (ioctl(sockfd, SIOCGIWSTATS, &wreq) == -1) {
        ADK_LOG_ERROR("getSSIDAndRSSI Invalid interface %s", iface.c_str());
    } else if (((static_cast<iw_statistics*>(wreq.u.data.pointer))->qual.updated & IW_QUAL_DBM) > 0) {
        int level = (static_cast<iw_statistics*>(wreq.u.data.pointer))->qual.level - 256;
        access_point_.rssi = static_cast<int32_t>(level);
    }
    close(sockfd);
}

}  // namespace iotivity_iotsys
}  // namespace adk
