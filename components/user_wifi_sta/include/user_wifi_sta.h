
#ifndef USER_WIFI_STA_H
#define USER_WIFI_STA_H

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/event_groups.h"

#include "esp_wifi.h"
#include "esp_wifi.h"
#include "esp_event.h"
#include "esp_mac.h"
#include "esp_netif.h"
#include "lwip/ip4_addr.h"
#include "lwip/err.h"
#include "lwip/sys.h"

#include "esp_system.h"
#include "esp_err.h"
#include "esp_log.h"

#define STA_SSID "XXX"
#define STA_PASS "xxxxxxx"

#define ESP_MAXIMUM_RETRY 5



esp_err_t wifi_init_sta(void);


#endif

