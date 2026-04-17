//          Copyright 2024 HOKUYO AUTOMATIC CO.,LTD.
//
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          https://www.boost.org/LICENSE_1_0.txt)

#ifndef ASYNC_HTTP_CLIENT_H
#define ASYNC_HTTP_CLIENT_H

#include <iostream>
#include <boost/asio.hpp>
#include <boost/thread.hpp>
#include <boost/beast.hpp>
#include <boost/bind/bind.hpp>

namespace YlmConfigurator
{

class AsyncHttpClient
{
public:
    AsyncHttpClient();
    ~AsyncHttpClient() {}
    using HttpRequest = boost::beast::http::request<boost::beast::http::string_body>;
    using HttpResponse = boost::beast::http::response<boost::beast::http::string_body>;
    AsyncHttpClient(const AsyncHttpClient &) = delete;
    AsyncHttpClient &operator=(const AsyncHttpClient &) = delete;
    /**
     * \brief Send an http request and receive a response.
     *
     * \param [in] host A hostname.
     * \param [in] request An http request.
     * \param [out] response An HTTP response from the sensor.
     * \return success or failure.
     */
    bool request(const std::string &host, const HttpRequest &request, HttpResponse &response);

    /**
     * \brief Set timeout. Default value is 3 seconds.
     *
     * \param [in] timeout A timeout. Be careful that the unit is second.
     */
    void setTimeout(const int timeout) { m_timeout = timeout; }

private:
    /**
     * \brief Connect to a host specified by the argument.
     *
     * \param [in] host A hostname.
     * \return Successful or failure.
     */
    bool connect(const std::string &host);

    /**
     * \brief Write the sensor the HTTP request.
     *
     * \param [in] request An HTTP request.
     * \return Successful or failure.
     */
    bool write(const HttpRequest &request);

    /**
     * \brief Read a response from the sensor.
     *
     * \param [out] response An HTTP response.
     * \return Successful or failure.
     */
    bool read(HttpResponse &response);

    /**
     * \brief Close the connection.
     */
    void close();

    /**
     * \brief Call the method when succeed to connect.
     */
    void connectCallback(const boost::system::error_code &error,
                         const boost::asio::ip::tcp::endpoint &endpoint);

    /**
     * \brief Call the method when succeed to read/write.
     */
    void readWriteCallback(const boost::system::error_code &error, std::size_t bytes_transferred);

    /**
     * \brief Execute an asynchronous operation.
     */
    void ioRun();

    /**
     * \brief Call the method when either occur timeout or succeed async operations such as open,
     * read and write.
     */
    void timerEvent(const boost::system::error_code &ec);

    /**
     * \brief Initialize Timer for async operations.
     */
    void initializeTimer();

    bool m_isConnected = false;
    bool m_expiredTimeout = false;
    int m_timeout = 3;

    boost::asio::io_context m_ioContext;
    boost::asio::ip::tcp::socket m_socket;
    boost::asio::steady_timer m_timer;
};
} // namespace YlmConfigurator

#endif
