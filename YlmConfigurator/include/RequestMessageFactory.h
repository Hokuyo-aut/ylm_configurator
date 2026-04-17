//          Copyright 2024 HOKUYO AUTOMATIC CO.,LTD.
//
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          https://www.boost.org/LICENSE_1_0.txt)

#ifndef REQUEST_FACTORY_H
#define REQUEST_FACTORY_H

#include <iostream>
#include <boost/beast.hpp>

namespace YlmConfigurator
{
/**
 * Create a HTTP request.
 */
class RequestMethod
{
public:
    RequestMethod() {}

    using HttpRequest = boost::beast::http::request<boost::beast::http::string_body>;

    /**
     * \brief create an HTTP GET method.
     *
     * \param [in] host A hostname.
     * \param [in] uri A uri.
     * \return An HTTP request using GET method.
     */
    static HttpRequest get(const std::string &host, const char *uri);

    /**
     * \brief create an HTTP POST method.
     *
     * \param [in] host A hostname.
     * \param [in] uri A uri.
     * \param [in] payload An HTTP request body.
     * \return An HTTP request using POST method.
     */
    static HttpRequest post(const std::string &host, const char *uri, const std::string &payload);
};
} // namespace YlmConfigurator

#endif
