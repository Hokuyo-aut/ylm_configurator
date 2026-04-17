//          Copyright 2024 HOKUYO AUTOMATIC CO.,LTD.
#include <type_traits>

#include "ScanParameterOpt.h"
#include "ScanParameterKey.h"

using namespace YlmConfigurator;
using namespace boost;

bool ScanParameterOpt::tryDecode(const boost::json::object &obj, ScanParameterOpt &data)
{
    data = ScanParameterOpt(obj);
    return true;
}

ScanParameterOpt::ScanParameterOpt()
    : mp_obj(nullptr)
{}

ScanParameterOpt::ScanParameterOpt(const ScanParameterOpt &opt)
    : mp_obj(opt.mp_obj)
{}

ScanParameterOpt::ScanParameterOpt(const json::object &obj)
    : mp_obj(std::make_shared<json::object>(obj))
{}

ScanParameterOpt &ScanParameterOpt::operator=(const ScanParameterOpt &opt)
{
    mp_obj = opt.mp_obj;
    return *this;
}

void ScanParameterOpt::retriveMinMax(MinMax<int> &value,
                                     const char *key,
                                     const char *minKey,
                                     const char *maxKey) const
{
    if (mp_obj == nullptr) {
        return;
    }

    auto *valPtr = mp_obj->if_contains(key);

    if (valPtr != nullptr && valPtr->is_object()) {
        auto &obj = valPtr->as_object();

        auto *min = obj.if_contains(minKey);
        auto *max = obj.if_contains(maxKey);

        if (min != nullptr && max != nullptr) {
            if (min->is_int64() && max->is_int64()) {
                value = MinMax<int>(static_cast<int>(min->as_int64()),
                                    static_cast<int>(max->as_int64()));
            }
        }
    }
}

void ScanParameterOpt::retriveMinMax(MinMax<double> &value,
                                     const char *key,
                                     const char *minKey,
                                     const char *maxKey) const
{

    if (mp_obj == nullptr) {
        return;
    }

    auto *valPtr = mp_obj->if_contains(key);

    if (valPtr != nullptr && valPtr->is_object()) {
        auto &obj = valPtr->as_object();

        auto *min = obj.if_contains(minKey);
        auto *max = obj.if_contains(maxKey);

        if (min != nullptr && max != nullptr) {
            if (min->is_double() && max->is_double()) {
                value = MinMax<double>(min->as_double(), max->as_double());
            }
        }
    }
}

static size_t intVec(std::vector<int> &vec, const json::array &aryPtr)
{
    size_t i = 0;
    for (; i < aryPtr.size(); i++) {
        if (aryPtr[i].is_int64() == false) {
            break;
        }

        vec.push_back(static_cast<int>(aryPtr[i].as_int64()));
    }

    return i;
}

static size_t doubleVec(std::vector<double> &vec, const json::array &aryPtr)
{
    size_t i = 0;
    for (; i < aryPtr.size(); i++) {
        if (aryPtr[i].is_double() == false) {
            break;
        }

        vec.push_back(aryPtr[i].as_double());
    }

    return i;
}

static size_t boolVec(std::vector<bool> &vec, const json::array &aryPtr)
{
    size_t i = 0;
    for (; i < aryPtr.size(); i++) {
        if (aryPtr[i].is_bool() == false) {
            break;
        }

        vec.push_back(aryPtr[i].as_bool());
    }

    return i;
}

using key = ScanParameterKey;

MinMax<double> ScanParameterOpt::angleRange() const
{
    MinMax<double> val;
    retriveMinMax(val, ScanParameterKey::angle, ScanParameterKey::angleMin,
                  ScanParameterKey::angleMax);
    return val;
}

bool ScanParameterOpt::contain(const std::string &key) const
{
    return mp_obj->contains(key);
}

MinMax<double> ScanParameterOpt::angleStep() const
{
    MinMax<double> val;
    retriveMinMax(val, ScanParameterKey::angle, ScanParameterKey::stepMin,
                  ScanParameterKey::stepMax);
    return val;
}

MinMax<int> ScanParameterOpt::fpsMultiple() const
{
    MinMax<int> val;
    retriveMinMax(val, ScanParameterKey::fps, ScanParameterKey::low, ScanParameterKey::high);
    return val;
}

MinMax<int> ScanParameterOpt::laserPowerPercent() const
{
    MinMax<int> val;
    retriveMinMax(val, ScanParameterKey::laserPower, ScanParameterKey::low, ScanParameterKey::high);
    return val;
}

MinMax<int> ScanParameterOpt::integratedTime() const
{
    MinMax<int> val;
    retriveMinMax(val, ScanParameterKey::integrated, ScanParameterKey::low, ScanParameterKey::high);
    return val;
}

std::vector<double> ScanParameterOpt::maxRange() const
{
    std::vector<double> val;
    retriveOptions<double>(val, ScanParameterKey::maxRange, doubleVec);
    return val;
}

std::vector<int> ScanParameterOpt::binning() const
{
    std::vector<int> val;
    retriveOptions<int>(val, ScanParameterKey::binning, intVec);
    return val;
}

MinMax<int> ScanParameterOpt::frameRateHz() const
{
    MinMax<int> val;
    retriveMinMax(val, ScanParameterKey::frameRate, ScanParameterKey::low, ScanParameterKey::high);
    return val;
}

std::vector<bool> ScanParameterOpt::interleave() const
{
    std::vector<bool> val;
    retriveOptions<bool>(val, ScanParameterKey::interleave, boolVec);
    return val;
}

MinMax<double> ScanParameterOpt::snrThreshold() const
{
    MinMax<double> val;
    retriveMinMax(val, ScanParameterKey::thr, ScanParameterKey::low, ScanParameterKey::high);
    return val;
}

std::vector<int> ScanParameterOpt::nnLevel() const
{
    std::vector<int> val;
    retriveOptions<int>(val, ScanParameterKey::nn, intVec);
    return val;
}

std::vector<int> ScanParameterOpt::userTag() const
{
    std::vector<int> val;
    retriveOptions<int>(val, ScanParameterKey::userTag, intVec);
    return val;
}

std::vector<int> ScanParameterOpt::dspMode() const
{
    std::vector<int> val;
    retriveOptions<int>(val, ScanParameterKey::dspMode, intVec);
    return val;
}

MinMax<int> ScanParameterOpt::hdrIntegratedTime() const
{
    MinMax<int> val;
    retriveMinMax(val, ScanParameterKey::hdrIntegrated, ScanParameterKey::low,
                  ScanParameterKey::high);
    return val;
}

MinMax<int> ScanParameterOpt::hdrLaserPowerPercent() const
{
    MinMax<int> val;
    retriveMinMax(val, ScanParameterKey::hdrLaserPower, ScanParameterKey::low,
                  ScanParameterKey::high);
    return val;
}

MinMax<double> ScanParameterOpt::hdrThreshold() const
{
    MinMax<double> val;
    retriveMinMax(val, ScanParameterKey::hdrThr, ScanParameterKey::low, ScanParameterKey::high);
    return val;
}
