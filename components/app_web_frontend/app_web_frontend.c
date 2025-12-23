// #include <esp_wifi.h>
// #include <esp_system.h>
// #include <esp_log.h>
// #include "esp_check.h"
// #include "app_web_frontend.h"


// static unsigned visitors = 0;
// static const char *TAG = "camera server";
// static camera_fb_t *webServer_pic;
// /* Function to free context */
// static void adder_free_func(void *ctx)
// {
//     ESP_LOGI(TAG, "/adder Free Context function called");
//     free(ctx);
// }
// /* This handler gets the present value of the accumulator */
// static esp_err_t adder_get_handler(httpd_req_t *req)
// {
//     /* Log total visitors */
//     unsigned *visitors = (unsigned *)req->user_ctx;
//     ESP_LOGI(TAG, "/adder visitor count = %d", ++(*visitors));

//     char outbuf[50];

//     /* Create session's context if not already available */
//     if (! req->sess_ctx) 
//     {
//         ESP_LOGI(TAG, "/adder GET allocating new session");
//         req->sess_ctx = malloc(sizeof(int));
//         ESP_RETURN_ON_FALSE(req->sess_ctx, ESP_ERR_NO_MEM, TAG, "Failed to allocate sess_ctx");
//         req->free_ctx = adder_free_func;
//         *(int *)req->sess_ctx = 0;
//     }
//     ESP_LOGI(TAG, "/adder GET handler send %d", *(int *)req->sess_ctx);
//     esp_camera_fb_get

//     // /* Respond with the accumulated value */
//     // snprintf(outbuf, sizeof(outbuf),"%d", *((int *)req->sess_ctx));
//     // httpd_resp_send(req, outbuf, HTTPD_RESP_USE_STRLEN);
//     const char index_html[] = R"rawliteral(
// <!doctype html>
// <html lang="en">
// <head>
//   <meta charset="utf-8" />
//   <meta name="viewport" content="width=device-width, initial-scale=1" />
//   <title>ESP32-CAM</title>
//   <style>
//     body { font-family: Arial, sans-serif; background:#f4f4f4; text-align:center; padding:20px; }
//     h1 { margin-bottom:20px; }
//     .viewer { background:#000; border-radius:6px; display:inline-block; max-width:100%; }
//     .viewer img { display:block; width:100%; height:auto; }
//     .controls { margin-top:15px; }
//     button { margin:5px; padding:8px 14px; font-size:14px; cursor:pointer; }
//   </style>
// </head>
// <body>
//   <h1>ESP32-CAM Webserver</h1>
//   <div class="viewer"><img id="stream" alt="Camera Stream" /></div>
//   <div class="controls">
//     <button onclick="startStream()">Start Stream</button>
//     <button onclick="stopStream()">Stop Stream</button>
//     <button onclick="takeSnapshot()">Take Snapshot</button>
//   </div>
//   <div style="margin-top:20px">
//     <img id="snapshot" alt="Snapshot" style="max-width:100%; display:none; border:1px solid #ccc; border-radius:4px;"/>
//   </div>
//   <script>
//     const stream = document.getElementById('stream');
//     const snapshot = document.getElementById('snapshot');
//     const STREAM_URL = '/stream';
//     const CAPTURE_URL = '/capture';
//     function startStream(){ stream.src = STREAM_URL; }
//     function stopStream(){ stream.src = ''; }
//     async function takeSnapshot(){
//       try{
//         const resp = await fetch(CAPTURE_URL + '?t=' + Date.now());
//         if(!resp.ok) throw new Error('HTTP ' + resp.status);
//         const blob = await resp.blob();
//         const url = URL.createObjectURL(blob);
//         snapshot.src = url;
//         snapshot.style.display = 'block';
//       }catch(err){ alert('Snapshot failed: ' + err.message); }
//     }
//   </script>
// </body>
// </html>
// )rawliteral";

//     httpd_resp_set_type(req, "text/html");
//     httpd_resp_send(req, index_html, HTTPD_RESP_USE_STRLEN);
//     return ESP_OK;

// }
// /*Define uri handler*/
// static const httpd_uri_t adder_get = {
//     .uri      = "/home",
//     .method   = HTTP_GET,
//     .handler  = adder_get_handler,
//     .user_ctx = &visitors
// };


// httpd_handle_t start_webserver()
// {
//     // Init configuration for webserver
//     httpd_config_t config = HTTPD_DEFAULT_CONFIG();
//     // Start the httpd server
//     ESP_LOGI(TAG, "Starting server on port: '%d'", config.server_port);
//     httpd_handle_t server; // webserver handler

//     if (httpd_start(&server, &config) == ESP_OK) {
//         // Set URI handlers
//         ESP_LOGI(TAG, "Registering URI handlers");
//         httpd_register_uri_handler(server, &adder_get);
//         // httpd_register_uri_handler(server, &adder_put);
//         // httpd_register_uri_handler(server, &adder_post);
//         return server;
//     }

//     ESP_LOGI(TAG, "Error starting server!");
//     return NULL;
// }