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

void NetworkSettingsHandler::getNetworkSettings(
    NetworkServerAttr* attr, OCEntityHandlerResult* result) {
    ADK_LOG_INFO("NetworkSettingsHandler::getNetworkSettings");

    AccessPointServerAttr access_point;
    NetworkInterfaceServerAttr ethernet_adapter;
    NetworkInterfaceServerAttr wifi_adapter;

    getNetworkInfo(&ethernet_adapter, &wifi_adapter, &access_point, result);
    attr->setAccessPoint(access_point);
    attr->setEthernetAdapter(ethernet_adapter);
    attr->setWifiAdapter(wifi_adapter);
}

void NetworkSettingsHandler::wifiConnected(std::string ssid, std::string rssi) {
    ADK_LOG_INFO("NetworkSettingsHandler::wifiConnected");
    NetworkServerAttr attr;
    OCEntityHandlerResult result = OC_EH_OK;
    AccessPointServerAttr access_point;
    access_point.setSSID(ssid);
    access_point.setRSSI(rssi);
    attr.setAccessPoint(access_point);

    NetworkInterfaceServerAttr ethernet_adapter;
    NetworkInterfaceServerAttr wifi_adapter;
    getNetworkInfo(&ethernet_adapter, &wifi_adapter, &access_point, &result);
    attr.setEthernetAdapter(ethernet_adapter);
    attr.setWifiAdapter(wifi_adapter);
    controller_->notifyNetworkSettings(attr.pack());
}

void NetworkSettingsHandler::wifiDisconnected() {
    ADK_LOG_INFO("NetworkSettingsHandler::wifiDisconnected");
    OCEntityHandlerResult result = OC_EH_OK;
    NetworkServerAttr attr;
    getNetworkSettings(&attr, &result);
    controller_->notifyNetworkSettings(attr.pack());
}

void NetworkSettingsHandler::getSSIDAndRSSI(const std::string& iface,
    std::string* ssid,
    std::string* rssi,
    OCEntityHandlerResult* result) {
    ADK_LOG_INFO("getSSIDAndRSSI interface %s", iface.c_str());
    int sockfd;
    char* id;
    id = new char[IW_ESSID_MAX_SIZE + 1];

    struct iwreq wreq;
    memset(&wreq, 0, sizeof(struct iwreq));
    wreq.u.essid.length = IW_ESSID_MAX_SIZE + 1;

    snprintf(wreq.ifr_name, iface.size() + 1, "%s", iface.c_str());

    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) == -1) {
        *result = OC_EH_ERROR;
        *ssid = "";
        *rssi = "";
        ADK_LOG_ERROR("getSSIDAndRSSI Cannot open socket errno = %d, err desp: %s", errno, strerror(errno));

        return;
    }

    wreq.u.essid.pointer = id;
    if (ioctl(sockfd, SIOCGIWESSID, &wreq) == -1) {
        *result = OC_EH_ERROR;
        *ssid = "";
        *rssi = "";
        ADK_LOG_ERROR("getSSIDAndRSSI Get ESSID ioctl failed errno = %d, err descp: %s", errno, strerror(errno));
        close(sockfd);
        return;
    }

    *ssid = static_cast<char*>(wreq.u.essid.pointer);

    // get rssi
    wreq.u.data.pointer = static_cast<iw_statistics*>(malloc(sizeof(iw_statistics)));
    wreq.u.data.length = sizeof(iw_statistics);

    if (ioctl(sockfd, SIOCGIWSTATS, &wreq) == -1) {
        *rssi = "";
        ADK_LOG_ERROR("getSSIDAndRSSI Invalid interface %s", iface.c_str());
    } else if (((static_cast<iw_statistics*>(wreq.u.data.pointer))->qual.updated & IW_QUAL_DBM) > 0) {
        int level = (static_cast<iw_statistics*>(wreq.u.data.pointer))->qual.level - 256;
        *rssi = std::to_string(level);
    }
    close(sockfd);
}

void NetworkSettingsHandler::getMACAddress(const std::string& iface,
    std::string* mac_address,
    OCEntityHandlerResult* result) {
    unsigned char mac_unformatted[6];
    char mac_formatted[18];
    int sockfd;
    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) == -1) {
        *result = OC_EH_ERROR;
        *mac_address = "";
        ADK_LOG_ERROR("getMACAddress couldnt open socket Invalid interface %s", iface.c_str());
        return;
    }
    struct ifreq ifr;
    ifr.ifr_addr.sa_family = AF_INET;
    strncpy(ifr.ifr_name, iface.c_str(), IFNAMSIZ - 1);

    if (ioctl(sockfd, SIOCGIFHWADDR, &ifr) == -1) {
        *result = OC_EH_ERROR;
        *mac_address = "";
        ADK_LOG_ERROR("getMACAddress ioctl failed Invalid interface %s", iface.c_str());
    } else {
        for (unsigned int i = 0; i < 6; i++) {
            mac_unformatted[i] = ifr.ifr_hwaddr.sa_data[i];
        }

        snprintf(mac_formatted, sizeof(mac_formatted), "%02x:%02x:%02x:%02x:%02x:%02x", mac_unformatted[0], mac_unformatted[1], mac_unformatted[2],
            mac_unformatted[3], mac_unformatted[4], mac_unformatted[5]);
        *mac_address = mac_formatted;
    }
    close(sockfd);
}

void NetworkSettingsHandler::getIPAddress(const std::string& iface,
    std::string* ip_address, OCEntityHandlerResult* result) {
    char address[INET_ADDRSTRLEN];
    int sockfd;

    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) == -1) {
        *result = OC_EH_ERROR;
        *ip_address = "";
        ADK_LOG_ERROR("getIPAddress couldnt open socket Invalid interface %s", iface.c_str());
        return;
    }
    struct ifreq ifr;
    ifr.ifr_addr.sa_family = AF_INET;
    strncpy(ifr.ifr_name, iface.c_str(), IFNAMSIZ - 1);

    if (ioctl(sockfd, SIOCGIFADDR, &ifr) == -1) {
        *result = OC_EH_ERROR;
        ADK_LOG_ERROR("getIPAddress ioctl failed Invalid interface %s", iface.c_str());
    } else {
        struct sockaddr_in* ipaddr;
        ipaddr = reinterpret_cast<struct sockaddr_in*>(&ifr.ifr_addr);
        if (inet_ntop(AF_INET, &ipaddr->sin_addr, address, INET_ADDRSTRLEN) != nullptr) {
            *ip_address = address;
        } else {
            *result = OC_EH_ERROR;
            *ip_address = "";
            ADK_LOG_ERROR("getIPAddress inet_ntop failed err desp: %s", strerror(errno));
        }
    }
    close(sockfd);
}

void NetworkSettingsHandler::getNetworkInfo(
    NetworkInterfaceServerAttr* eth_adapter,
    NetworkInterfaceServerAttr* wifi_adapter,
    AccessPointServerAttr* accessPointAttr,
    OCEntityHandlerResult* result) {
    ADK_LOG_INFO("NetworkSettingsHandler::getNetworkInfo");

    eth_adapter->setConnectedState(false);
    wifi_adapter->setConnectedState(false);

    struct ifaddrs *addrs, *tmp;

    if (getifaddrs(&addrs) == -1) {
        ADK_LOG_ERROR("NetworkSettingsHandler::getNetworkInfo coudln't get interface addresses");
        *result = OC_EH_ERROR;
        return;
    }

    tmp = addrs;

    while (tmp != nullptr) {
        if ((tmp->ifa_addr != nullptr) && (tmp->ifa_addr->sa_family == AF_PACKET)) {
            std::string iface(tmp->ifa_name);

            if (iface == "lo") {  // skip loopback interface
                tmp = tmp->ifa_next;
                continue;
            }

            // check if wireless
            int sockfd = -1;
            struct iwreq pwrq;
            memset(&pwrq, 0, sizeof(pwrq));
            strncpy(pwrq.ifr_name, tmp->ifa_name, IFNAMSIZ);

            if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
                ADK_LOG_ERROR("getNetworkInfo couldnt open socket Invalid interface");
                *result = OC_EH_ERROR;
                return;
            }

            if (ioctl(sockfd, SIOCGIWNAME, &pwrq) == -1) {
                // wired

                // check for ethernet address
                if (iface.find("eth0") == 0) {
                    // ethernet interface
                    std::string ip_address;
                    std::string mac_address;
                    getIPAddress(iface, &ip_address, result);
                    getMACAddress(iface, &mac_address, result);

                    eth_adapter->setIPAddress(ip_address);
                    eth_adapter->setConnectedState(!ip_address.empty());
                    eth_adapter->setMacAddress(mac_address);
                } else {
                    ADK_LOG_INFO("NetworkSettingsHandler::getNetworkInfo Unknown wired interface %s ", iface.c_str());
                }
            } else {
                // wireless
                if (iface.find("wl") == 0) {
                    std::string ip_address;
                    std::string mac_address;
                    getIPAddress(iface, &ip_address, result);
                    getMACAddress(iface, &mac_address, result);

                    wifi_adapter->setIPAddress(ip_address);
                    wifi_adapter->setConnectedState(!ip_address.empty());
                    wifi_adapter->setMacAddress(mac_address);
                    if (!ip_address.empty()) {
                        std::string essid, rssi;
                        getSSIDAndRSSI(iface, &essid, &rssi, result);
                        accessPointAttr->setSSID(essid);
                        accessPointAttr->setRSSI(rssi);
                    }
                } else {
                    ADK_LOG_INFO("NetworkSettingsHandler::getNetworkInfo Unknown wireless interface %s ", iface.c_str());
                }
            }

            close(sockfd);
        }
        tmp = tmp->ifa_next;
    }

    freeifaddrs(addrs);
}

}  // namespace iotivity_iotsys
}  // namespace adk
