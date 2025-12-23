/*
 * SPDX-FileCopyrightText: 2023 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"

#include "esp_event.h"
#include "nvs_flash.h"
#include "esp_log.h"


#include "app_wifi.h"
#include "esp_camera.h"
#include "app_web_frontend.h"
#include "app_CameraHdl.h"

// support IDF 5.x
#ifndef portTICK_RATE_MS
#define portTICK_RATE_MS portTICK_PERIOD_MS
#endif


static const char *TAG = "pic server";

esp_err_t start_pic_server(void);



void app_main()
{
    app_wifi_start_connection();
    /* Check the image format supported by your camera sensor.
     * Typically, when you need to obtain a larger resolution image, increase the xclk clock frequency.
     * Similarly, when you need a smaller resolution image, please use a smaller xclk clock frequency,
     * otherwise the warning `EV-EOF-OVF` may be triggered.
     */
    init_camera(10000000, PIXFORMAT_YUV422, FRAMESIZE_QVGA, 2);

    TEST_ESP_OK(start_pic_server());


    // start_webserver(pic);

    ESP_LOGI(TAG, "Begin capture frame");
    vTaskDelay(5000 / portTICK_RATE_MS);
}