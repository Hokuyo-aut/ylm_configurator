//          Copyright 2024 HOKUYO AUTOMATIC CO.,LTD.
#include "AsyncHttpClient.h"

using namespace YlmConfigurator;

using boost::placeholders::_1;
using boost::placeholders::_2;
using HttpRequest = AsyncHttpClient::HttpRequest;
using HttpResponse = AsyncHttpClient::HttpResponse;

AsyncHttpClient::AsyncHttpClient()
    : m_ioContext()
    , m_socket(m_ioContext)
    , m_timer(m_ioContext)
{}

bool AsyncHttpClient::request(const std::string &host,
                              const HttpRequest &request,
                              HttpResponse &response)
{
    bool result = false;
    if (connect(host)) {
        if (write(request)) {
            result = read(response);
        }
    }
    close();
    return result;
}

bool AsyncHttpClient::connect(const std::string &host)
{
    boost::asio::ip::tcp::resolver resolver(m_ioContext);
    boost::asio::ip::tcp::resolver::results_type endpoints;
    try {
        endpoints = resolver.resolve(host, "http");
    } catch (...) {
        return false;
    }

    initializeTimer();

    boost::asio::async_connect(m_socket, endpoints,
                               boost::bind(&AsyncHttpClient::connectCallback, this, _1, _2));

    ioRun();

    return !m_expiredTimeout;
}

bool AsyncHttpClient::write(const HttpRequest &request)
{
    if (!m_isConnected) {
        return false;
    }
    initializeTimer();

    boost::beast::http::async_write(m_socket, request,
                                    boost::bind(&AsyncHttpClient::readWriteCallback, this, _1, _2));

    ioRun();

    return !m_expiredTimeout;
}

bool AsyncHttpClient::read(HttpResponse &response)
{
    if (!m_isConnected) {
        return false;
    }
    initializeTimer();

    boost::beast::flat_buffer buf;
    boost::beast::http::async_read(m_socket, buf, response,
                                   boost::bind(&AsyncHttpClient::readWriteCallback, this, _1, _2));

    ioRun();

    return !m_expiredTimeout;
}

void AsyncHttpClient::close()
{
    try {
        // 非同期処理停止
        m_socket.cancel();
        // 切断処理
        m_socket.close();
    } catch (...) {
    }
    m_isConnected = false;
}

void AsyncHttpClient::connectCallback(const boost::system::error_code &error,
                                      const boost::asio::ip::tcp::endpoint & /* endpoint*/)
{
    m_timer.cancel();
    m_isConnected = !error;
}

void AsyncHttpClient::readWriteCallback(const boost::system::error_code & /* error*/,
                                        std::size_t /* bytes_transferred*/)
{
    m_timer.cancel();
}

void AsyncHttpClient::ioRun()
{
    while (m_ioContext.run_one()) {
        // タイムアウトまたは通信処理が終了したかどうか
    }

    m_ioContext.reset();
}

void AsyncHttpClient::timerEvent(const boost::system::error_code &ec)
{
    if (!ec) {
        // タイムアウト発生
        close();
        m_expiredTimeout = true;
    }
}

void AsyncHttpClient::initializeTimer()
{
    m_expiredTimeout = false;
    m_timer.expires_after(std::chrono::seconds(m_timeout));
    m_timer.async_wait(boost::bind(&AsyncHttpClient::timerEvent, this, _1));
}
