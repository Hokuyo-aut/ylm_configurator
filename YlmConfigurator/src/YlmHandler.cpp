//          Copyright 2024 HOKUYO AUTOMATIC CO.,LTD.

#include "YlmHandler.h"
#include "State.h"
#include "HttpClientHandler.h"
#include "AsyncHttpClient.h"
#include "Data/SensorId.h"
#include "Data/ScanParameterData.h"
#include "Data/SystemVersionData.h"
#include "Data/ScanParameterOpt.h"
#include "Data/State.h"
#include "Data/PersistentSettings.h"
#include "Data/TimeSyncStatus.h"

#include <boost/beast.hpp>
#include <boost/json.hpp>
#include <type_traits>

using namespace YlmConfigurator;
using namespace boost;
using namespace boost::beast;

using HttpResponse = Handler::HttpResponse;
using JsonObject = Handler::JsonObject;

namespace
{

bool isResponseStatusOK(HttpResponse &response)
{
    return response.result() == http::status::ok;
}

bool strToBoostJsonObj(const std::string &target, JsonObject &obj)
{
    boost::json::error_code ec;
    boost::json::value value = boost::json::parse(target, ec);

    if (ec) {
        std::cerr << "Failed to parse JSON : " << ec.message() << std::endl;
        return false;
    }

    if (!value.is_object()) {
        std::cerr << "The body isn't object type." << std::endl;
        return false;
    }

    obj = value.as_object();
    return true;
}

const char *scanParamURI = "scan_parameters";
const char *scanParamOptURI = "scan_parameters/opts";
const char *systemVersionURI = "system_version";
const char *stateURI = "state";
const char *startScanURI = "start_scan";
const char *stopScanURI = "stop_scan";
const char *messagesURI = "messages";
const char *restartURI = "restart";
const char *sensorIdURI = "sensor_id";
const char *persistentSettingsURI = "persistent_settings";
const char *timeSyncStatusURI = "time_sync_status";
const char *disableURI = "disable";
const char *success = "SUCCESS";
} // namespace

class Handler::Impl
{
public:
    Impl() = default;
    Impl(const Impl &) = delete;
    Impl &operator=(const Impl &) = delete;

    HttpClientHandler client;

    bool
    tryGet(const char *uri, boost::json::object &body, http::response<http::string_body> &response)
    {
        if (client.tryGet(uri, response)) {
            if (isResponseStatusOK(response)) {
                return strToBoostJsonObj(response.body(), body);
            }
            return false;
        } else {
            return false;
        }
    }

    // get parameter then decode the response.
    // NOTE: DecodeType must have static tryDecode method.
    //       arg 1:JsonObject
    //       arg 2:DecordeType
    template <typename DecodeType>
    bool getHelper(const char *uri, std::string &response, DecodeType &container)
    {
        JsonObject body;
        http::response<http::string_body> rawResponse;
        if (tryGet(uri, body, rawResponse)) {
            bool result = DecodeType::tryDecode(body, container);
            response = rawResponse.body();
            return result;
        } else {
            return false;
        }
    }

    bool scanHelper(std::string &response, const char *uri)
    {
        json::object empty;
        HttpResponse rawResponse;
        if (client.tryPost(uri, empty, rawResponse)) {
            response = rawResponse.body();
            return response.find(success) != std::string::npos;
        } else {
            return false;
        }
    }

    bool simpleGetHelper(std::string &response, const char *uri)
    {
        HttpResponse rawResponse;
        if (client.tryGet(uri, rawResponse)) {
            response = rawResponse.body();
            return true;
        } else {
            return false;
        }
    }

    bool simplePostHelper(std::string &response, const char *uri)
    {
        JsonObject empty;
        HttpResponse rawResponse;
        if (client.tryPost(uri, empty, rawResponse)) {
            response = rawResponse.body();
            return true;
        } else {
            return false;
        }
    }
};

Handler::Handler()
{
    mp_pimpl = new Impl();
}

Handler::~Handler()
{
    delete mp_pimpl;
}

bool Handler::tryGetState(std::string &response, State &state)
{
    return mp_pimpl->getHelper(stateURI, response, state);
}

bool Handler::tryStartScan(std::string &response)
{
    return mp_pimpl->scanHelper(response, startScanURI);
}

bool Handler::tryStopScan(std::string &response)
{
    return mp_pimpl->scanHelper(response, stopScanURI);
}

bool Handler::tryGetScanParam(std::string &response, ScanParameterData &param)
{
    return mp_pimpl->getHelper(scanParamURI, response, param);
}

bool Handler::tryGetScanParamOption(std::string &response, ScanParameterOpt &opt)
{
    return mp_pimpl->getHelper(scanParamOptURI, response, opt);
}

bool Handler::tryPostScanParam(std::string &response, const ScanParameterData &param)
{
    std::shared_ptr<JsonObject> jsonData = param.get();
    HttpResponse rawResponse;

    if (mp_pimpl->client.tryPost(scanParamURI, *jsonData.get(), rawResponse)) {
        bool result = isResponseStatusOK(rawResponse);
        response = rawResponse.body();
        return result;
    }

    return false;
}

bool Handler::tryGetSystemVersion(std::string &response, SystemVersionData &version)
{
    return mp_pimpl->getHelper(systemVersionURI, response, version);
}

bool Handler::tryGetMessages(std::string &response)
{
    return mp_pimpl->simplePostHelper(response, messagesURI);
}

bool Handler::tryGetSensorId(std::string &response, SensorId &sensorId)
{
    return mp_pimpl->getHelper(sensorIdURI, response, sensorId);
}

bool Handler::tryPostRestart(std::string &response)
{
    return mp_pimpl->simplePostHelper(response, restartURI);
}

bool Handler::tryGetPersistentSettings(std::string &response, PersistentSettings &settings)
{
    return mp_pimpl->getHelper(persistentSettingsURI, response, settings);
}

bool Handler::tryPostDisable(std::string &response)
{
    return mp_pimpl->simplePostHelper(response, disableURI);
}

bool Handler::tryGetTimeSyncStatus(std::string &response, TimeSyncStatus &status)
{
    return mp_pimpl->getHelper(timeSyncStatusURI, response, status);
}

void Handler::setTimeout(const int timeout)
{
    mp_pimpl->client.setTimeout(timeout);
}

void Handler::setHost(const std::string &host)
{
    mp_pimpl->client.setHost(host);
}
