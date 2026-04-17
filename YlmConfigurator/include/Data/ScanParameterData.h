//          Copyright 2024 HOKUYO AUTOMATIC CO.,LTD.
//
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          https://www.boost.org/LICENSE_1_0.txt)

#ifndef HMSCANPARAMETER_H
#define HMSCANPARAMETER_H

#include <vector>
#include <tuple>
#include <memory>

#include "Data/ScanParameterKey.h"
#include "Data/AngleRangeData.h"
#include "Data/MaxRangeData.h"

#include <boost/json.hpp>

namespace YlmConfigurator
{

struct ScanParameterEntry {
    AngleRangeData angleRange;
    int fpsMultiple;
    int frameRate;
    int laserPower;
    int integratedTime;
    int binning;
    double snrThreshold;
    int nnLevel;
    int userTag;
    int hdrLaserPower;
    int hdrIntegratedTime;
};

/**
 * A data class for scan_parameter parameter.
 */
class ScanParameterData
{
public:
    using JsonObject = boost::json::object;
    ScanParameterData();
    ScanParameterData(const JsonObject &obj);
    ~ScanParameterData() {}

    /**
     * @brief Get the number of fovs.
     */
    size_t size() const;

    std::shared_ptr<JsonObject> get() const { return mp_obj; }

    /**
     * @brief Set the parameters per fovs.
     */
    bool setEntries(const std::vector<ScanParameterEntry> &entries);
    std::vector<ScanParameterEntry> getEntries() const;

    MaxRangeData maxRange() const;
    void setMaxRange(const MaxRangeData &data);

    bool interleave() const;
    void setInterleave(bool value);

    int dspMode() const;
    void setDspMode(int value);

    int hdrThreshold() const;
    void setHdrThreshold(int value);

    static bool tryDecode(JsonObject &obj, ScanParameterData &data);

private:
    std::shared_ptr<JsonObject> mp_obj;
};

} // namespace YlmConfigurator
#endif // HMSCANPARAMETER_H
