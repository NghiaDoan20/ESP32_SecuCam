#include <esp_wifi.h>
#include <esp_system.h>
#include <esp_log.h>
#include "esp_check.h"
#include "app_web_frontend.h"

static unsigned visitors = 0;
static const char *TAG = "camera server";
/* Function to free context */
static void adder_free_func(void *ctx)
{
    ESP_LOGI(TAG, "/adder Free Context function called");
    free(ctx);
}
/* This handler gets the present value of the accumulator */
static esp_err_t adder_get_handler(httpd_req_t *req)
{
    /* Log total visitors */
    unsigned *visitors = (unsigned *)req->user_ctx;
    ESP_LOGI(TAG, "/adder visitor count = %d", ++(*visitors));

    char outbuf[50];

    /* Create session's context if not already available */
    if (! req->sess_ctx) 
    {
        ESP_LOGI(TAG, "/adder GET allocating new session");
        req->sess_ctx = malloc(sizeof(int));
        ESP_RETURN_ON_FALSE(req->sess_ctx, ESP_ERR_NO_MEM, TAG, "Failed to allocate sess_ctx");
        req->free_ctx = adder_free_func;
        *(int *)req->sess_ctx = 0;
    }
    ESP_LOGI(TAG, "/adder GET handler send %d", *(int *)req->sess_ctx);

    // /* Respond with the accumulated value */
    // snprintf(outbuf, sizeof(outbuf),"%d", *((int *)req->sess_ctx));
    // httpd_resp_send(req, outbuf, HTTPD_RESP_USE_STRLEN);
    const char* html_content = "<!DOCTYPE html><html><head><title>ESP32 Web Server</title></head><body><h1>Hello from ESP32!</h1></body></html>";
    httpd_resp_set_type(req, "text/html");
    httpd_resp_send(req, html_content, HTTPD_RESP_USE_STRLEN);
    return ESP_OK;

}
/*Define uri handler*/
static const httpd_uri_t adder_get = {
    .uri      = "/home",
    .method   = HTTP_GET,
    .handler  = adder_get_handler,
    .user_ctx = &visitors
};


httpd_handle_t start_webserver(void)
{
    // Init configuration for webserver
    httpd_config_t config = HTTPD_DEFAULT_CONFIG();
    // Start the httpd server
    ESP_LOGI(TAG, "Starting server on port: '%d'", config.server_port);
    httpd_handle_t server; // webserver handler

    if (httpd_start(&server, &config) == ESP_OK) {
        // Set URI handlers
        ESP_LOGI(TAG, "Registering URI handlers");
        httpd_register_uri_handler(server, &adder_get);
        // httpd_register_uri_handler(server, &adder_put);
        // httpd_register_uri_handler(server, &adder_post);
        return server;
    }

    ESP_LOGI(TAG, "Error starting server!");
    return NULL;
}