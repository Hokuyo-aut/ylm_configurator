//          Copyright 2024 HOKUYO AUTOMATIC CO.,LTD.
#ifndef PERSISTENT_SETTINGS_H
#define PERSISTENT_SETTINGS_H

#include <boost/json/object.hpp>

namespace YlmConfigurator
{
class PersistentSettings
{
public:
    std::string frontendOption;
    std::string ptp4l_options;
    std::string ntp_server;
    std::string ipaddr;
    std::string netmask_cidr;
    std::string gateway;

    static bool tryDecode(boost::json::object &data, PersistentSettings &decodedData)
    {
        const char *frontendOptionKey = "frontend_options";
        const char *ptp4lOptionsKey = "ptp4l_options";
        const char *ntpServerKey = "ntp_server";
        const char *ipaddrKey = "ipaddr";
        const char *netmaskKey = "netmask_cidr";
        const char *gatewayKey = "gateway";

        try {
            decodedData.frontendOption = data[frontendOptionKey].as_string().c_str();
            decodedData.ptp4l_options = data[ptp4lOptionsKey].as_string().c_str();
            decodedData.ntp_server = data[ntpServerKey].as_string().c_str();
            decodedData.ipaddr = data[ipaddrKey].as_string().c_str();
            decodedData.netmask_cidr = data[netmaskKey].as_string().c_str();
            decodedData.gateway = data[gatewayKey].as_string().c_str();
        } catch (...) {
            return false;
        }
        return true;
    }
};
} // namespace YlmConfigurator

#endif