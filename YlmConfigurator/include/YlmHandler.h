//          Copyright 2024 HOKUYO AUTOMATIC CO.,LTD.
//
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          https://www.boost.org/LICENSE_1_0.txt)

#ifndef RESTHANDLER_H
#define RESTHANDLER_H

#include <iostream>
#include <map>
#include <memory>
#include <boost/beast.hpp>
#include <boost/json/object.hpp>

namespace YlmConfigurator
{
class SensorId;
class SystemVersionData;
class State;
class ScanParameterData;
class ScanParameterOpt;
class PersistentSettings;
class TimeSyncStatus;

/**
 * \brief The class handles GET/POST methods of various APIs that can communicate to the sensor.
 */
class Handler
{
public:
    explicit Handler();
    ~Handler();
    using HttpResponse = boost::beast::http::response<boost::beast::http::string_body>;
    using JsonObject = boost::json::object;

    /**
     * \brief                   Get system versions.
     * \param [out] response    An HTTP response from the sensor.
     * \param [out] version     Version information of the sensor.
     * \return true             The request accepted.
     * \return false            The sensor didn't respond or the response status is invalid.
     */
    bool tryGetSystemVersion(std::string &response, SystemVersionData &version);

    /**
     * \brief                   Get a current state of the sensor.
     * \param [out] response    An HTTP response from the sensor.
     * \param [out] state       The current state of the sensor.
     * \return true             The request accepted.
     * \return false            The sensor didn't respond or the response status is invalid.
     */
    bool tryGetState(std::string &response, State &state);

    /**
     * @brief                   Get sensor ID.
     * @param response          An HTTP response from the sensor.
     * @param sensorId          The serial number of the sensor.
     * @return true             The request accepted.
     * @return false            The sensor didn't respond or the response status is invalid.
     */
    bool tryGetSensorId(std::string &response, SensorId &sensorId);

    /**
     * \brief                   Start scanning.
     * \param [out] response    An HTTP response from the sensor.
     * \return true             The request accepted.
     * \return false            The sensor didn't respond or the response status is invalid.
     */
    bool tryStartScan(std::string &response);

    /**
     * \brief                   Stop scanning.
     * \param [out] response    An HTTP response from the sensor.
     * \return true             The request accepted.
     * \return false            The sensor didn't respond or the response status is invalid.
     */
    bool tryStopScan(std::string &response);

    /**
     * \brief                   Get scan parameters that are configured in the sensor.
     * \param [out] response    An HTTP response from the sensor.
     * \param [out] param       The argument will be set only if the return value is true.
     *                          It is a scan parameter currently set in the sensor.
     * \return true             The request accepted.
     * \return false            The sensor didn't respond or the response status is invalid.
     */
    bool tryGetScanParam(std::string &response, ScanParameterData &param);

    /**
     * \brief                   Get scan parameter's options.
     * \param [out] response    An HTTP response from the sensor.
     * \param [out] opt         The argument will be set only if the return value is true.
     *                          The sensor can accept values which are within the values.
     * \return true             The request accepted.
     * \return false            The sensor didn't respond or the response status is invalid.
     */
    bool tryGetScanParamOption(std::string &response, ScanParameterOpt &opt);

    /**
     * \brief                   Post scan parameters you'd like to set.
     * \param [out] response    An HTTP response from the sensor.
     * \param [in] param        scan parameters you'd like to set.
     * \return true             The request accepted.
     * \return false            The sensor didn't respond or the response status is invalid.
     */
    bool tryPostScanParam(std::string &response, const ScanParameterData &param);

    /**
     * \brief                   Get messages of the sensor.
     * \param [out] response    An HTTP response from the sensor.
     * \return true             The request accepted.
     * \return false            The sensor didn't respond or the response status is invalid.
     */
    bool tryGetMessages(std::string &response);

    /**
     * \brief                   Restart the sensor.
     * \param [out] response    An HTTP response from the sensor
     * \return true             The request accepted.
     * \return false            The sensor didn't respond or the response status is invalid.
     */
    bool tryPostRestart(std::string &response);

    bool tryGetPersistentSettings(std::string &response, PersistentSettings &settings);

    bool tryGetTimeSyncStatus(std::string &response, TimeSyncStatus &status);

    /**
     * \brief                   Transit to a state where the sensor can power down.
     * \param [out] response    An HTTP response from the sensor.
     * \return true             The request accepted.
     * \return false            The sensor didn't respond or the response status is invalid.
     */
    bool tryPostDisable(std::string &response);

    /**
     * \brief               Set timeout. Default value is 3 seconds.
     * \param [in] timeout  timeout[sec].
     */
    void setTimeout(const int timeout);

    /**
     * \brief               Set hostname. Default is 192.168.0.10
     * \param [in] host     hostname.
     */
    void setHost(const std::string &host);

private:
    class Impl;
    Impl *mp_pimpl;
};
} // namespace YlmConfigurator
#endif
