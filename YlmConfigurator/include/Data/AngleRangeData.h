//          Copyright 2024 HOKUYO AUTOMATIC CO.,LTD.

#ifndef ANGLERANGEDATA_H
#define ANGLERANGEDATA_H

namespace YlmConfigurator
{
class AngleRangeData
{
public:
    AngleRangeData()
        : begin(-45)
        , end(45)
        , step(1.0)
    {}
    /**
     * \brief
     * Set the begin variable, the end variable and the step variable.
     * Please note that the begin variable always smaller than the end variable;
     *
     * \param [in] begin	start angle.
     * \param [in] end		end angle.
     * \param [in] step		step angle.
     */
    AngleRangeData(double begin, double end, double step)
    {
        if (begin < end) {
            this->begin = begin;
            this->end = end;
        } else {
            this->begin = end;
            this->end = begin;
        }

        this->step = step;
    }

    double begin;
    double end;
    double step;
};
} // namespace YlmConfigurator

#endif // !ANGLERANGEDATA_H
