//          Copyright 2024 HOKUYO AUTOMATIC CO.,LTD.
#ifndef SENSORID_H
#define SENSORID_H

#include <string>
#include <boost/json/object.hpp>

namespace YlmConfigurator
{
class SensorId
{
public:
    std::string id; // Sensor ID

    static bool tryDecode(boost::json::object &data, SensorId &decodedData)
    {
        const char *idKey = "sensor_id";
        try {
            decodedData.id = data[idKey].as_string().c_str();
        } catch (...) {
            return false;
        }
        return true;
    }
};
} // namespace YlmConfigurator

#endif