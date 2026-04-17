//          Copyright 2024 HOKUYO AUTOMATIC CO.,LTD.
#ifndef TIME_SYNC_STATUS_H
#define TIME_SYNC_STATUS_H

#include <boost/json/object.hpp>

namespace YlmConfigurator
{
class TimeSyncStatus
{
public:
    std::string systemClockSynced;
    static bool tryDecode(boost::json::object &data, TimeSyncStatus &decodedData)
    {
        static constexpr const char *timeSyncStatusKey = "system_clock_synced";
        try {
            decodedData.systemClockSynced = data[timeSyncStatusKey].as_string().c_str();
        } catch (...) {
        }

        return true; // Return true if decoding is successful
    }
};
} // namespace YlmConfigurator

#endif