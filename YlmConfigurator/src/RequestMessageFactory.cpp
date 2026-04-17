#include "RequestMessageFactory.h"

namespace http = boost::beast::http;
using namespace YlmConfigurator;
using HttpRequest = RequestMethod::HttpRequest;

/**
 * \brief Create an HTTP request with JSON content type.
 */
static HttpRequest jsonType(const std::string &host, const char *uri, const http::verb &method)
{
    std::string requestUri = std::string("/") + uri;
    HttpRequest request(method, requestUri, 11);
    request.set(http::field::host, host);
    request.set(http::field::content_type, "application/json");
    return request;
}

HttpRequest RequestMethod::get(const std::string &host, const char *uri)
{
    return jsonType(host, uri, http::verb::get);
}

HttpRequest
RequestMethod::post(const std::string &host, const char *uri, const std::string &payload)
{
    HttpRequest request = jsonType(host, uri, http::verb::post);
    request.body() = payload;
    request.prepare_payload();
    return request;
}
