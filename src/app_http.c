#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <zephyr/net/socket.h>
#include <zephyr/net/http/server.h>
#include <zephyr/net/http/service.h>

LOG_MODULE_REGISTER(http_app, LOG_LEVEL_DBG);
#include <zephyr/net/http/parser.h>
#define HTTP_PORT 80
static uint16_t bacnet_http_service_port = HTTP_PORT;
static int bacnet_http_service_user = 0;

const char home_page[] = "<html><body><h1>Welcome to the BACnet HTTP Server</h1></body></html>";

HTTP_SERVICE_DEFINE(http_bacnet, NULL, &bacnet_http_service_port, 1, 2, &bacnet_http_service_user);

static struct http_resource_detail_static home_page_resource_detail = {
    .common = {
        .type = HTTP_RESOURCE_TYPE_STATIC,
        .bitmask_of_supported_http_methods = BIT(HTTP_GET),
        .content_type = "text/html",
    },
    .static_data = home_page,
    .static_data_len = sizeof(home_page),
};

HTTP_RESOURCE_DEFINE(bacnet_home, http_bacnet, "/", &home_page_resource_detail);

void http_app_init(void)
{
    LOG_INF("Starting HTTP server on port %d", bacnet_http_service_port);
    http_server_start();
}