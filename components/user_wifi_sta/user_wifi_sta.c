



#include "user_wifi_sta.h"

const static char* TAG = "WIFI";
static bool attempt_reconnect = false;
static int s_retry_num = 0;
static EventGroupHandle_t s_wifi_event_group;
static esp_netif_t* esp_netif_sta = NULL;

// ------------------------------------------------------
// Event bits for event group 
#define WIFI_CONNECTED_BIT BIT0
#define WIFI_FAIL_BIT BIT1 

static char *get_wifi_sta_disconnection_string(wifi_err_reason_t wifi_err_reason)
{
    switch(wifi_err_reason)            //switch wifi error reason
    {
    case WIFI_REASON_UNSPECIFIED:
        return "WIFI_REASON_UNSPECIFIED";
    case WIFI_REASON_AUTH_EXPIRE:
        return "WIFI_REASON_AUTH_EXPIRE";
    case WIFI_REASON_AUTH_LEAVE:
        return "WIFI_REASON_AUTH_LEAVE";
    case WIFI_REASON_ASSOC_EXPIRE:
        return "WIFI_REASON_ASSOC_EXPIRE";
    case WIFI_REASON_ASSOC_TOOMANY:
        return "WIFI_REASON_ASSOC_TOOMANY";
    case WIFI_REASON_NOT_AUTHED:
        return "WIFI_REASON_NOT_AUTHED";
    case WIFI_REASON_NOT_ASSOCED:
        return "WIFI_REASON_NOT_ASSOCED";
    case WIFI_REASON_ASSOC_LEAVE:
        return "WIFI_REASON_ASSOC_LEAVE";
    case WIFI_REASON_ASSOC_NOT_AUTHED:
        return "WIFI_REASON_ASSOC_NOT_AUTHED";
    case WIFI_REASON_DISASSOC_PWRCAP_BAD:
        return "WIFI_REASON_DISASSOC_PWRCAP_BAD";
    case WIFI_REASON_DISASSOC_SUPCHAN_BAD:
        return "WIFI_REASON_DISASSOC_SUPCHAN_BAD";
    case WIFI_REASON_BSS_TRANSITION_DISASSOC:
        return "WIFI_REASON_BSS_TRANSITION_DISASSOC";
    case WIFI_REASON_IE_INVALID:
        return "WIFI_REASON_IE_INVALID";
    case WIFI_REASON_MIC_FAILURE:
        return "WIFI_REASON_MIC_FAILURE";
    case WIFI_REASON_4WAY_HANDSHAKE_TIMEOUT:
        return "WIFI_REASON_4WAY_HANDSHAKE_TIMEOUT";
    case WIFI_REASON_GROUP_KEY_UPDATE_TIMEOUT:
        return "WIFI_REASON_GROUP_KEY_UPDATE_TIMEOUT";
    case WIFI_REASON_IE_IN_4WAY_DIFFERS:
        return "WIFI_REASON_IE_IN_4WAY_DIFFERS";
    case WIFI_REASON_GROUP_CIPHER_INVALID:
        return "WIFI_REASON_GROUP_CIPHER_INVALID";
    case WIFI_REASON_PAIRWISE_CIPHER_INVALID:
        return "WIFI_REASON_PAIRWISE_CIPHER_INVALID";
    case WIFI_REASON_AKMP_INVALID:
        return "WIFI_REASON_AKMP_INVALID";
    case WIFI_REASON_UNSUPP_RSN_IE_VERSION:
        return "WIFI_REASON_UNSUPP_RSN_IE_VERSION";
    case WIFI_REASON_INVALID_RSN_IE_CAP:
        return "WIFI_REASON_INVALID_RSN_IE_CAP";
    case WIFI_REASON_802_1X_AUTH_FAILED:
        return "WIFI_REASON_802_1X_AUTH_FAILED";
    case WIFI_REASON_CIPHER_SUITE_REJECTED:
        return "WIFI_REASON_CIPHER_SUITE_REJECTED";
    case WIFI_REASON_TDLS_PEER_UNREACHABLE:
        return "WIFI_REASON_TDLS_PEER_UNREACHABLE";
    case WIFI_REASON_TDLS_UNSPECIFIED:
        return "WIFI_REASON_TDLS_UNSPECIFIED";
    case WIFI_REASON_SSP_REQUESTED_DISASSOC:
        return "WIFI_REASON_SSP_REQUESTED_DISASSOC";
    case WIFI_REASON_NO_SSP_ROAMING_AGREEMENT:
        return "WIFI_REASON_NO_SSP_ROAMING_AGREEMENT";
    case WIFI_REASON_BAD_CIPHER_OR_AKM:
        return "WIFI_REASON_BAD_CIPHER_OR_AKM";
    case WIFI_REASON_NOT_AUTHORIZED_THIS_LOCATION:
        return "WIFI_REASON_NOT_AUTHORIZED_THIS_LOCATION";
    case WIFI_REASON_SERVICE_CHANGE_PERCLUDES_TS:
        return "WIFI_REASON_SERVICE_CHANGE_PERCLUDES_TS";
    case WIFI_REASON_UNSPECIFIED_QOS:
        return "WIFI_REASON_UNSPECIFIED_QOS";
    case WIFI_REASON_NOT_ENOUGH_BANDWIDTH:
        return "WIFI_REASON_NOT_ENOUGH_BANDWIDTH";
    case WIFI_REASON_MISSING_ACKS:
        return "WIFI_REASON_MISSING_ACKS";
    case WIFI_REASON_EXCEEDED_TXOP:
        return "WIFI_REASON_EXCEEDED_TXOP";
    case WIFI_REASON_STA_LEAVING:
        return "WIFI_REASON_STA_LEAVING";
    case WIFI_REASON_END_BA:
        return "WIFI_REASON_END_BA";
    case WIFI_REASON_UNKNOWN_BA:
        return "WIFI_REASON_UNKNOWN_BA";
    case WIFI_REASON_TIMEOUT:
        return "WIFI_REASON_TIMEOUT";
    case WIFI_REASON_PEER_INITIATED:
        return "WIFI_REASON_PEER_INITIATED";
    case WIFI_REASON_AP_INITIATED:
        return "WIFI_REASON_AP_INITIATED";
    case WIFI_REASON_INVALID_FT_ACTION_FRAME_COUNT:
        return "WIFI_REASON_INVALID_FT_ACTION_FRAME_COUNT";
    case WIFI_REASON_INVALID_PMKID:
        return "WIFI_REASON_INVALID_PMKID";
    case WIFI_REASON_INVALID_MDE:
        return "WIFI_REASON_INVALID_MDE";
    case WIFI_REASON_INVALID_FTE:
        return "WIFI_REASON_INVALID_FTE";
    case WIFI_REASON_TRANSMISSION_LINK_ESTABLISH_FAILED:
        return "WIFI_REASON_TRANSMISSION_LINK_ESTABLISH_FAILED";
    case WIFI_REASON_ALTERATIVE_CHANNEL_OCCUPIED:
        return "WIFI_REASON_ALTERATIVE_CHANNEL_OCCUPIED";
    case WIFI_REASON_BEACON_TIMEOUT:
        return "WIFI_REASON_BEACON_TIMEOUT";
    case WIFI_REASON_NO_AP_FOUND:
        return "WIFI_REASON_NO_AP_FOUND";
    case WIFI_REASON_AUTH_FAIL:
        return "WIFI_REASON_AUTH_FAIL";
    case WIFI_REASON_ASSOC_FAIL:
        return "WIFI_REASON_ASSOC_FAIL";
    case WIFI_REASON_HANDSHAKE_TIMEOUT:
        return "WIFI_REASON_HANDSHAKE_TIMEOUT";
    case WIFI_REASON_CONNECTION_FAIL:
        return "WIFI_REASON_CONNECTION_FAIL";
    case WIFI_REASON_AP_TSF_RESET:
        return "WIFI_REASON_AP_TSF_RESET";
    case WIFI_REASON_ROAMING:
        return "WIFI_REASON_ROAMING";
    case WIFI_REASON_ASSOC_COMEBACK_TIME_TOO_LONG:
        return "WIFI_REASON_ASSOC_COMEBACK_TIME_TOO_LONG";
    case WIFI_REASON_SA_QUERY_TIMEOUT:
        return "WIFI_REASON_SA_QUERY_TIMEOUT";
    case WIFI_REASON_NO_AP_FOUND_W_COMPATIBLE_SECURITY:
         return "WIFI_REASON_NO_AP_FOUND_W_COMPATIBLE_SECURITY";
    default:
         return "UNKNOWN";  
    }
}

// -------------------------------------------------------------------
// sta event handler 
static void sta_event_handler(void* arg, esp_event_base_t event_base, 
            int32_t event_id, void* event_data)
{

    if(event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_START)
        esp_wifi_connect(); // if wifi event and wifi event STA start
    else if(event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_DISCONNECTED)
    {   // if WiFi was disconnected get the wifi event id
        wifi_event_sta_disconnected_t* wifi_event_sta_disconnected = event_data;
        // Generate a warning with dosconnection reason
       ESP_LOGW(TAG, "DISCONNECTED %d: %s", wifi_event_sta_disconnected->reason,       
                 get_wifi_sta_disconnection_string(wifi_event_sta_disconnected->reason));
        if(attempt_reconnect)
        {
            if(wifi_event_sta_disconnected->reason == WIFI_REASON_NO_AP_FOUND || // no ap found
               wifi_event_sta_disconnected->reason == WIFI_REASON_ASSOC_LEAVE || // assoc leave
               wifi_event_sta_disconnected->reason == WIFI_REASON_AUTH_EXPIRE || // auth expire
               wifi_event_sta_disconnected->reason == WIFI_REASON_HANDSHAKE_TIMEOUT) 
            {
                if(s_retry_num < ESP_MAXIMUM_RETRY)
                {// Retry to connect to AP
                    esp_wifi_connect();
                    s_retry_num++;
                    ESP_LOGW(TAG,"Retry to connect to AP %s.",STA_SSID);
                }
                else
                {   // Failure to connect generate and event
                    ESP_LOGE(TAG,"Connect to the AP %s fail.",STA_SSID);
                    xEventGroupSetBits(s_wifi_event_group,WIFI_FAIL_BIT);
                }
            }
        }
    }
    else if(event_base == IP_EVENT && event_id == IP_EVENT_STA_GOT_IP)
    {//if ip event and ip event station got ip
     //get ip event data
        ip_event_got_ip_t* event = (ip_event_got_ip_t*) event_data;
        ESP_LOGW(TAG,"got IP:" IPSTR, IP2STR(&event->ip_info.ip));
        s_retry_num = 0;
        xEventGroupSetBits(s_wifi_event_group,WIFI_CONNECTED_BIT); 
    }
}


// -------------------------------------------------------------------
// sta event handler 
esp_err_t wifi_init_sta(void)
{
    s_wifi_event_group = xEventGroupCreate(); // Create an event group

    // Initialize ESP network interface
    ESP_ERROR_CHECK(esp_netif_init());
    // Create an default event loop to manage the wifi events
    ESP_ERROR_CHECK(esp_event_loop_create_default());
    // Create default WiFi Station 
    esp_netif_sta = esp_netif_create_default_wifi_sta();

    // Configure static IP for Stations
    /* esp_netif_ip_info_t ip_info;
    IP4_ADDR(&ip_info.ip, 192, 168, 1, 1);
    IP4_ADDR(&ip_info.gw, 192, 168, 1, 1);
    IP4_ADDR(&ip_info.netmask, 255, 255, 255, 0);
    ESP_ERROR_CHECK(esp_netif_dhcps_stop(esp_netif_sta)); // Stop DHCP server first if running
    ESP_ERROR_CHECK(esp_netif_set_ip_info(esp_netif_sta, &ip_info));
    ESP_ERROR_CHECK(esp_netif_dhcps_start(esp_netif_sta)); // Restart DHCP server with new config
    */
    // Define default configurations for wifi settings
    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT(); 
    ESP_ERROR_CHECK(esp_wifi_init(&cfg));
    // Register an event handler for WiFi event
    ESP_ERROR_CHECK(esp_event_handler_register(WIFI_EVENT,
                    ESP_EVENT_ANY_ID,&sta_event_handler,NULL));
    // Register an event handler fo IP event
    ESP_ERROR_CHECK(esp_event_handler_register(IP_EVENT,
                    IP_EVENT_STA_GOT_IP,&sta_event_handler,NULL));
    // Enable try reconnection for especific cases
    attempt_reconnect = true;
    // ESP_ERROR_CHECK(esp_wifi_set_storage(WIFI_STORAGE_RAM));

    wifi_config_t wifi_config = 
    {
        .sta = 
        {
            .ssid = STA_SSID, // Network SSID
            .password = STA_PASS, // Network password
            .threshold.authmode = WIFI_AUTH_WPA2_PSK,
            .pmf_cfg = // Protected Management Frame
            {
                .capable = true,
                .required = false
            },
        },
    };

    // Set WiFi mode to SPA 
    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
    // Set WiFi configuration
    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_STA,&wifi_config));
    // Start WiFi 
    ESP_ERROR_CHECK(esp_wifi_start());

    ESP_LOGI(TAG,"wifi_init_sta finished.");

    /*
     * Wait until the connection is stabilished (WIFI_CONNECTED_BIT) or
     * connection failure for the maximum number o re-tries (WIFI_FAIL_BIT)
     * These bits are set in event_handler_sta
     * Variable bits contains the beits before call returned,
     * and it is possible to check which event happened
     * */  
    EventBits_t bits = xEventGroupWaitBits(s_wifi_event_group,
    WIFI_CONNECTED_BIT | WIFI_FAIL_BIT,pdFALSE,pdFALSE,portMAX_DELAY);
    
    if(bits & WIFI_CONNECTED_BIT)
    {
        ESP_LOGI(TAG,"Connected to AP SSID: %s",STA_SSID);
        return ESP_OK;
    }
    else if (bits&WIFI_FAIL_BIT)
        ESP_LOGE(TAG,"Failed to connect to SSID: %s",STA_SSID);
    else
        ESP_LOGE(TAG,"Unespected event.");

    return ESP_FAIL;
}








