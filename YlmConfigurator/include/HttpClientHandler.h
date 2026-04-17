//          Copyright 2024 HOKUYO AUTOMATIC CO.,LTD.
//
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          https://www.boost.org/LICENSE_1_0.txt)

#ifndef HTTPCLIENT_H
#define HTTPCLIENT_H

#include <iostream>
#include <memory>

#include <boost/beast.hpp>
#include <boost/json/object.hpp>
#include "AsyncHttpClient.h"

namespace YlmConfigurator
{
/**
 * \brief The class executes only GET/POST methods.
 */
class HttpClientHandler
{
public:
    explicit HttpClientHandler();
    ~HttpClientHandler();

    using HttpResponse = boost::beast::http::response<boost::beast::http::string_body>;

    /**
     * \brief Execute GET method.
     *
     * \param [in] uri A uri.
     * \param [out] response An HTTP response from the sensor.
     * \return Whether the sensor responded within a timeout or not.
     */
    bool tryGet(const char *uri, HttpResponse &response);

    /**
     * \brief Execute POST method.
     *
     * \param [in] uri A uri.
     * \param [in] payload An HTTP request body.
     * \param [out] response An HTTP response from the sensor.
     * \return Whether the sensor responded within a timeout or not.
     */
    bool tryPost(const char *uri, boost::json::object payload, HttpResponse &response);

    /**
     * \brief Execute post method.
     * The method doesn't have an arugment to set a payload.
     *
     * \param [in] uri A uri.
     * \param [out] response An HTTP response from the sensor.
     * \return Whether the sensor responded within a timeout or not.
     */
    bool tryPost(const char *uri, HttpResponse &response);

    /**
     * \brief Set a timeout. The default value is 3 seconds.
     *
     *  \param [in] timeout Be careful that the unit is second.
     */
    void setTimeout(const int timeout) { m_client->setTimeout(timeout); }

    /**
     * \brief Set a hostname. The default value is 192.168.0.10
     *
     * \param [in] host A hostname.
     */
    void setHost(const std::string &host) { m_host = host; }

private:
    int m_timeout = 3;

    std::string m_host = "192.168.0.10";

    HttpResponse m_httpResponse;

    AsyncHttpClient *m_client;

    bool _tryPost(const char *uri, const std::string &payload, HttpResponse &response);
};
} // namespace YlmConfigurator
#endif
