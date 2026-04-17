//          Copyright 2024 HOKUYO AUTOMATIC CO.,LTD.
#ifndef MAX_RANGE_DATA_H
#define MAX_RANGE_DATA_H

#include <cmath>

namespace YlmConfigurator
{

enum MaxRangeType {
    longRange,
    shortRange,
};

class MaxRangeData
{
public:
    MaxRangeData()
        : m_type(MaxRangeType::shortRange)
    {}

    MaxRangeData(MaxRangeType type)
        : m_type(type)
    {}

    MaxRangeData(double value)
    {
        m_type = std::fabs(value - shortRangeM) < 0.1 ? MaxRangeType::shortRange
                                                      : MaxRangeType::longRange;
    }

    double toDouble() const
    {
        return m_type == MaxRangeType::shortRange ? shortRangeM : longRangeM;
    }

    bool operator==(MaxRangeData const &other) const { return m_type == other.m_type; }

    bool operator!=(MaxRangeData const &other) const { return m_type != other.m_type; }

    MaxRangeType type() const { return m_type; }

    static constexpr double shortRangeM = 25.2;
    static constexpr double longRangeM = 32.4;

private:
    MaxRangeType m_type;
};

} // namespace YlmConfigurator

#endif // ! MAX_RANGE_DATA_H
