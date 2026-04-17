//          Copyright 2024 HOKUYO AUTOMATIC CO.,LTD.
#ifndef YLM_SCAN_PARAMETER_OPT_H
#define YLM_SCAN_PARAMETER_OPT_H

#include <vector>
#include <memory>

#include <boost/json.hpp>
#include "ScanParameterKey.h"

namespace YlmConfigurator
{

template <class T> class MinMax
{
public:
    MinMax() {}
    MinMax(T min, T max)
        : m_min(min)
        , m_max(max)
    {}

    T max() const { return m_max; }
    T min() const { return m_min; }

private:
    T m_min;
    T m_max;
};

class ScanParameterOpt
{
public:
    ScanParameterOpt();
    ScanParameterOpt(const boost::json::object &obj);
    ScanParameterOpt(const ScanParameterOpt &opt);

    ScanParameterOpt &operator=(const ScanParameterOpt &opt);

    MinMax<double> angleRange() const;
    MinMax<double> angleStep() const;
    MinMax<int> fpsMultiple() const;
    MinMax<int> laserPowerPercent() const;
    MinMax<int> integratedTime() const;
    std::vector<double> maxRange() const;
    std::vector<int> binning() const;
    MinMax<int> frameRateHz() const;
    std::vector<bool> interleave() const;
    MinMax<double> snrThreshold() const;
    std::vector<int> nnLevel() const;
    std::vector<int> userTag() const;
    std::vector<int> dspMode() const;
    MinMax<int> hdrIntegratedTime() const;
    MinMax<int> hdrLaserPowerPercent() const;
    MinMax<double> hdrThreshold() const;

    bool contain(const std::string &key) const;

    static bool tryDecode(const boost::json::object &obj, ScanParameterOpt &data);

private:
    std::shared_ptr<boost::json::object> mp_obj;

    void retriveMinMax(MinMax<double> &value,
                       const char *key,
                       const char *minKey,
                       const char *maxKey) const;
    void retriveMinMax(MinMax<int> &value,
                       const char *key,
                       const char *minKey,
                       const char *maxKey) const;
    template <typename T>
    bool
    retriveOptions(std::vector<T> &vec,
                   const char *key,
                   std::function<size_t(std::vector<T> &, const boost::json::array &)> func) const;
};

template <typename T>
bool ScanParameterOpt::retriveOptions(
    std::vector<T> &vec,
    const char *key,
    std::function<size_t(std::vector<T> &, const boost::json::array &)> func) const
{
    if (mp_obj == nullptr) {
        return false;
    }

    auto *valPtr = mp_obj->if_contains(key);

    if (valPtr != nullptr && valPtr->is_object()) {
        auto *obj = valPtr->as_object().if_contains(ScanParameterKey::options);
        if (obj->is_array()) {
            auto &aryPtr = obj->as_array();

            size_t i = func(vec, aryPtr);

            if (i == aryPtr.size()) {
                return true;
            }

            return false;
        }
    }

    return false;
}
} // namespace YlmConfigurator

#endif
