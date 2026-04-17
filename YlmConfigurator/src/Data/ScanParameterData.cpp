//          Copyright 2024 HOKUYO AUTOMATIC CO.,LTD.
#include "ScanParameterData.h"
#include "ScanParameterKey.h"
#include "AngleRangeData.h"
#include "MaxRangeData.h"

#include <unordered_map>

using namespace boost;

namespace YlmConfigurator
{

using JsonObject = ScanParameterData::JsonObject;
using JsonArray = boost::json::array;
using JsonValue = boost::json::value;
using namespace boost;

ScanParameterData::ScanParameterData()
{
    mp_obj = std::make_shared<JsonObject>(JsonObject());
    (*mp_obj)[ScanParameterKey::interleave] = false;
    (*mp_obj)[ScanParameterKey::dspMode] = 0;
    (*mp_obj)[ScanParameterKey::hdrThr] = 4095;
    (*mp_obj)[ScanParameterKey::maxRange] = JsonArray(1);
    JsonArray &array = (*mp_obj)[ScanParameterKey::maxRange].as_array();
    array[0] = MaxRangeData::longRangeM;
}

bool ScanParameterData::tryDecode(JsonObject &obj, ScanParameterData &data)
{
    data = ScanParameterData(obj);
    return true;
}

ScanParameterData::ScanParameterData(const JsonObject &obj)
{
    // call copy construcotor.
    mp_obj = std::make_shared<JsonObject>(JsonObject(obj));
}

bool ScanParameterData::setEntries(const std::vector<ScanParameterEntry> &entries)
{
    auto size = entries.size();
    if (size == 0) {
        return false;
    }

    static const std::string angleKey = ScanParameterKey::angle;
    static const std::string fpsKey = ScanParameterKey::fps;
    static const std::string frameRateKey = ScanParameterKey::frameRate;
    static const std::string laserPowerKey = ScanParameterKey::laserPower;
    static const std::string integratedKey = ScanParameterKey::integrated;
    static const std::string binningKey = ScanParameterKey::binning;
    static const std::string snrThresholdKey = ScanParameterKey::thr;
    static const std::string nnKey = ScanParameterKey::nn;
    static const std::string userTagKey = ScanParameterKey::userTag;
    static const std::string hdrLaserPowerKey = ScanParameterKey::hdrLaserPower;
    static const std::string hdrIntegratedKey = ScanParameterKey::hdrIntegrated;
    static const std::string maxRangeKey = ScanParameterKey::maxRange;

    std::unordered_map<std::string, JsonArray> map;
    JsonArray &angle = map[angleKey] = JsonArray(size);
    JsonArray &fps = map[fpsKey] = JsonArray(size);
    JsonArray &frame = map[frameRateKey] = JsonArray(size);
    JsonArray &power = map[laserPowerKey] = JsonArray(size);
    JsonArray &integrated = map[integratedKey] = JsonArray(size);
    JsonArray &binningArray = map[binningKey] = JsonArray(size);
    JsonArray &snrThresholdArray = map[snrThresholdKey] = JsonArray(size);
    JsonArray &nnLevelArray = map[nnKey] = JsonArray(size);
    JsonArray &userTagArray = map[userTagKey] = JsonArray(size);
    JsonArray &hdrLaserPowerArray = map[hdrLaserPowerKey] = JsonArray(size);
    JsonArray &hdrIntegratedArray = map[hdrIntegratedKey] = JsonArray(size);
    JsonArray &maxRangeArray = map[maxRangeKey] = JsonArray(size);

    auto maxRangeData = maxRange().toDouble();

    for (size_t i = 0; i < size; i++) {
        json::array temp;
        const auto &entry = entries[i];
        const auto &value = entry.angleRange;
        temp.emplace_back(value.begin);
        temp.emplace_back(value.end);
        temp.emplace_back(value.step);
        angle[i] = (temp);

        fps[i] = entry.fpsMultiple;
        frame[i] = entry.frameRate;
        power[i] = entry.laserPower;
        integrated[i] = entry.integratedTime;

        binningArray[i] = entry.binning;
        snrThresholdArray[i] = entry.snrThreshold;
        nnLevelArray[i] = entry.nnLevel;
        userTagArray[i] = entry.userTag;
        hdrLaserPowerArray[i] = entry.hdrLaserPower;
        hdrIntegratedArray[i] = entry.hdrIntegratedTime;
        maxRangeArray[i] = maxRangeData;
    }

    for (const auto &pair : map) {
        (*mp_obj)[pair.first] = pair.second;
    }

    return true;
}

static void setAngleElement(double &dst, const JsonValue &val, double defVal)
{
    dst = val.is_double() ? val.as_double() : defVal;
}

/**
 * @brief Get the Value Object from obj variable. if not exists, return null.
 */
static const JsonValue *getValueObject(const char *key, std::shared_ptr<JsonObject> obj, size_t index)
{
    const json::value *value = obj->if_contains(key);

    if (value != nullptr && value->is_array()) {
        const JsonArray &array = value->as_array();
        return &array[index];
    } else {
        return nullptr;
    }
}

// for int
static void
setValue(int &dst, const char *key, std::shared_ptr<JsonObject> obj, size_t index, int defVal)
{
    const JsonValue *value = getValueObject(key, obj, index);
    dst = value != nullptr ? static_cast<int>(value->as_int64()) : defVal;
}

// for double
static void
setValue(double &dst, const char *key, std::shared_ptr<JsonObject> obj, size_t index, double defVal)
{
    const JsonValue *value = getValueObject(key, obj, index);
    dst = value != nullptr ? value->as_double() : defVal;
}

std::vector<ScanParameterEntry> ScanParameterData::getEntries() const
{
    JsonValue *angle = mp_obj->if_contains(ScanParameterKey::angle);
    size_t size; // number of entry
    if (angle != nullptr && angle->is_array()) {
        const JsonArray &angleArray = angle->as_array();
        size = angleArray.size();
    } else {
        return {};
    }

    std::vector<ScanParameterEntry> entries(size);

    for (size_t i = 0; i < size; i++) {
        JsonArray &angleArray = angle->as_array();
        JsonArray &element = angleArray[i].as_array();
        ScanParameterEntry &entry = entries[i];
        AngleRangeData &data = entry.angleRange;
        setAngleElement(data.begin, element[0], -45);
        setAngleElement(data.end, element[1], 45);
        setAngleElement(data.step, element[2], 1.0);

        setValue(entry.fpsMultiple, ScanParameterKey::fps, mp_obj, i, 1);
        setValue(entry.frameRate, ScanParameterKey::frameRate, mp_obj, i, 900);
        setValue(entry.laserPower, ScanParameterKey::laserPower, mp_obj, i, 1);
        setValue(entry.integratedTime, ScanParameterKey::integrated, mp_obj, i, 1);
        setValue(entry.binning, ScanParameterKey::binning, mp_obj, i, 2);
        setValue(entry.snrThreshold, ScanParameterKey::thr, mp_obj, i, 511.0);
        setValue(entry.nnLevel, ScanParameterKey::nn, mp_obj, i, 0);
        setValue(entry.userTag, ScanParameterKey::userTag, mp_obj, i, static_cast<int>(i));
        setValue(entry.hdrLaserPower, ScanParameterKey::hdrLaserPower, mp_obj, i, 100);
        setValue(entry.hdrIntegratedTime, ScanParameterKey::hdrIntegrated, mp_obj, i, 2);
    }

    return entries;
}

size_t ScanParameterData::size() const
{
    JsonValue *val = mp_obj->if_contains(ScanParameterKey::angle);

    if (val != nullptr && val->is_array()) {
        const JsonArray &angleArray = val->as_array();
        return angleArray.size();
    }

    return 0;
}

MaxRangeData ScanParameterData::maxRange() const
{
    double retVal = MaxRangeData::longRangeM;

    JsonValue *val = mp_obj->if_contains(ScanParameterKey::maxRange);

    if (val != nullptr && val->is_array()) {
        const JsonArray &ary = val->as_array();
        // retrive the head element.
        // because the parameter per fovs is the same.
        if (ary.size() > 0) {
            retVal = ary[0].as_double();
        }
    }

    return MaxRangeData(retVal);
}

void ScanParameterData::setMaxRange(const MaxRangeData &data)
{
    JsonValue *val = mp_obj->if_contains(ScanParameterKey::maxRange);
    if (val != nullptr && val->is_array()) {
        JsonArray &ary = val->as_array();
        for (size_t i = 0; i < ary.size(); i++) {
            ary[i] = data.toDouble();
        }
    }
}

static int getInt(std::shared_ptr<JsonObject> obj, const std::string &key)
{
    const JsonValue *ptr = obj->if_contains(key);
    return (ptr != nullptr && ptr->is_int64()) ? static_cast<int>(ptr->as_int64()) : 0;
}

bool ScanParameterData::interleave() const
{
    JsonValue *val = mp_obj->if_contains(ScanParameterKey::interleave);
    if (val != nullptr && val->is_bool()) {
        return val->as_bool();
    } else {
        return false;
    }
}

void ScanParameterData::setInterleave(bool value)
{
    (*mp_obj)[ScanParameterKey::interleave] = value;
}

int ScanParameterData::dspMode() const
{
    return getInt(mp_obj, ScanParameterKey::dspMode);
}

void ScanParameterData::setDspMode(int value)
{
    (*mp_obj)[ScanParameterKey::dspMode] = value;
}

int ScanParameterData::hdrThreshold() const
{
    return getInt(mp_obj, ScanParameterKey::hdrThr);
}

void ScanParameterData::setHdrThreshold(int value)
{
    (*mp_obj)[ScanParameterKey::hdrThr] = value;
}

} // namespace YlmConfigurator
