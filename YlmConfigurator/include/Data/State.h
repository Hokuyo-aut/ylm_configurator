//          Copyright 2024 HOKUYO AUTOMATIC CO.,LTD.
//
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          https://www.boost.org/LICENSE_1_0.txt)

#ifndef STATE_H
#define STATE_H

#include <boost/json/object.hpp>

namespace YlmConfigurator
{
class State
{
public:
    std::string state;

    /**
     * Convert a JSON data into a String.
     *
     * \param [in] data 	JSON data retrieved from the sensor.
     * \param [out] state 	The current state of the sensor.
     * \return Success or failure.
     */
    static bool tryDecode(boost::json::object &data, State &state)
    {
        static std::string stateKey = "state";
        try {
            auto strState = data[stateKey].as_string();
            state.state = strState.c_str();
        } catch (...) {
            return false;
        }
        return true;
    }
};
} // namespace YlmConfigurator

#endif // !STATE_H
