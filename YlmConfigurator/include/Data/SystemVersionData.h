//          Copyright 2024 HOKUYO AUTOMATIC CO.,LTD.
#ifndef HMSYSTEMVERSION_H
#define HMSYSTEMVERSION_H

#include <string>
#include <boost/json/object.hpp>

namespace YlmConfigurator
{
/**
 * system_version parameter.
 */
class SystemVersionData
{
public:
    std::string firmwareSha;
    std::string osBuildSha;
    std::string osBuildNumber;
    std::string osBuildVersion;
    std::string manifest;
    std::string manifestSha;

    /**
     * \brief                   Convert a JSON data into a SystemVersionData class.
     * \param [in]  data        JSON data retrieved from the sensor.
     * \param [out] decodedData A data that is converted JSON data into a SystemVersionData class.
     * \return
     */
    static bool tryDecode(boost::json::object &data, SystemVersionData &decodedData)
    {
        static std::string systemVersionKey = "system_version";
        static std::string firmwareShaKey = "firmware_sha";
        static std::string osBuildShaKey = "os_build_sha";
        static std::string osBuildNumberKey = "os_build_number";
        static std::string osBuildVersionKey = "os_build_version";
        static std::string manifestShaKey = "manifest_sha";

        decodedData = SystemVersionData();

        try {
            auto systemVersion = data[systemVersionKey].as_object();
            if (systemVersion.contains(firmwareShaKey)) {
                decodedData.firmwareSha = systemVersion[firmwareShaKey].as_string().c_str();
            }
            decodedData.osBuildSha = systemVersion[osBuildShaKey].as_string().c_str();
            decodedData.osBuildNumber = systemVersion[osBuildNumberKey].as_string().c_str();
            decodedData.osBuildVersion = systemVersion[osBuildVersionKey].as_string().c_str();
            decodedData.manifestSha = systemVersion[manifestShaKey].as_string().c_str();
        } catch (...) {
            return false;
        }

        return true;
    }
};
} // namespace YlmConfigurator
#endif // !HMSYSTEMVERSION_H
