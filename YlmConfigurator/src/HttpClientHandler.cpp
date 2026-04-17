//          Copyright 2024 HOKUYO AUTOMATIC CO.,LTD.
#include "HttpClientHandler.h"

#include <boost/beast.hpp>
#include <boost/beast/core.hpp>
#include <locale>
#include <codecvt>
#include <boost/asio/connect.hpp>
#include <boost/asio/ip/tcp.hpp>
#include <boost/json.hpp>
#include <boost/bind.hpp>
#include <boost/asio/placeholders.hpp>
#include "RequestMessageFactory.h"

using namespace YlmConfigurator;

using tcp = boost::asio::ip::tcp;
using namespace boost::beast;
using HttpResponse = HttpClientHandler::HttpResponse;
using HttpRequest = RequestMethod::HttpRequest;

HttpClientHandler::HttpClientHandler()
    : m_client(new AsyncHttpClient())
{}

HttpClientHandler::~HttpClientHandler()
{
    delete m_client;
}

bool HttpClientHandler::tryGet(const char *uri, HttpResponse &response)
{
    HttpRequest request = RequestMethod::get(m_host.c_str(), uri);
    return m_client->request(m_host, request, response);
}

bool HttpClientHandler::tryPost(const char *uri,
                                boost::json::object payload,
                                HttpResponse &response)
{
    return _tryPost(uri, boost::json::serialize(payload), response);
}

bool HttpClientHandler::tryPost(const char *uri, HttpResponse &response)
{
    return _tryPost(uri, "", response);
}

bool HttpClientHandler::_tryPost(const char *uri,
                                 const std::string &payload,
                                 HttpResponse &response)
{
    HttpRequest request = RequestMethod::post(m_host, uri, payload);
    return m_client->request(m_host, request, response);
}
