// #include <stdio.h>
// #include <string.h>
// #include "freertos/FreeRTOS.h"
// #include "freertos/task.h"
// #include "driver/uart.h"
// #include "esp_log.h"

// #define MODEM_UART_NUM      UART_NUM_1
// #define MODEM_TX_PIN        4
// #define MODEM_RX_PIN        5
// #define BUF_SIZE            (216)
// #define TASK_SIZE           (4096)

// #define SUC_RESPONSE      "+QGPSLOC:"
// #define ERROR_RESPONSE      "+CME ERROR:"

// static const char *TAG = "EC200U_GPS";
// char response[BUF_SIZE];


// //Handle wifi functions

// int send_AT_command(const char* command, char* response, int response_size, int timeout_ms) 
// {
//     if (command == NULL) {
//         ESP_LOGE(TAG, "INVALID PARAMETERS: command is NULL");
//         return -1;
//     }
    
//     memset(response, 0, response_size);

//     ESP_LOGI(TAG, "Sending AT: %s", command);

//     uart_write_bytes(MODEM_UART_NUM, command, strlen(command));
//     uart_write_bytes(MODEM_UART_NUM, "\r\n", 2);
//     uart_wait_tx_done(MODEM_UART_NUM, pdMS_TO_TICKS(100));

//     int bytes_read = uart_read_bytes(MODEM_UART_NUM, (uint8_t*)response, 
//                                      response_size - 1, pdMS_TO_TICKS(timeout_ms));

//     if (bytes_read > 0) {
//         response[bytes_read] = '\0';
//         // ESP_LOGI(TAG, "Resp: %s", response);
//         return bytes_read;
//     } else {
//         ESP_LOGW(TAG, "No response");
//         return 0;
//     }
// }

// void gps_task(void *pvParameters)
// {
//     // Step 1: Enable GPS
//     int res1 = send_AT_command("AT+QGPS=0", response, sizeof(response), 10000);
//     int res = send_AT_command("AT+QGPS=1", response, sizeof(response), 20000);
//     if (res > 0) {
//         if (strstr(response, "OK")) {
//             ESP_LOGI(TAG, "GPS enabled successfully");
//         } else if (strstr(response, "ERROR")) {
//             ESP_LOGW(TAG, "GPS already enabled");
//         }
//     }

//     // Step 2: Loop for location
//     while (1) {
//         res = send_AT_command("AT+QGPSLOC=0", response, sizeof(response), 10000);

//         if (res > 0) {
//             if (strstr(response, SUC_RESPONSE)) {
//                 ESP_LOGI(TAG, " Location: %s", response);

//                 // write command to send thi to the http
//             } 
            
//             else if (strstr(response, ERROR_RESPONSE)) {
//                 ESP_LOGW(TAG, " Invalid location, retrying...");
//                 vTaskDelay(pdMS_TO_TICKS(2000));
//                 continue; // retry immediately
//             }
//         }
//         // Wait 10 seconds before next location request
//         vTaskDelay(pdMS_TO_TICKS(10000));
//     }
// }

// void app_main(void) 
// {
//     uart_config_t uart_config = {
//         .baud_rate = 115200,
//         .data_bits = UART_DATA_8_BITS,
//         .parity    = UART_PARITY_DISABLE,
//         .stop_bits = UART_STOP_BITS_1,
//         .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
//         .source_clk = UART_SCLK_APB
//     };
    
//     uart_driver_install(MODEM_UART_NUM, BUF_SIZE * 2, 0, 0, NULL, 0);
//     uart_param_config(MODEM_UART_NUM, &uart_config);
//     uart_set_pin(MODEM_UART_NUM, MODEM_TX_PIN, MODEM_RX_PIN,
//                  UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);

//     vTaskDelay(pdMS_TO_TICKS(2000));

//     xTaskCreate(gps_task, "gps_task", TASK_SIZE, NULL, 5, NULL);
// }


// #include <stdio.h>
// #include <string.h>
// #include "freertos/FreeRTOS.h"
// #include "freertos/task.h"
// #include "driver/uart.h"
// #include "esp_log.h"

// #define MODEM_UART_NUM      UART_NUM_1
// #define MODEM_TX_PIN        4
// #define MODEM_RX_PIN        5
// #define BUF_SIZE            (512)
// #define TASK_SIZE           (4096)

// #define MQTT_CONNECTED      "+QMTCONN:"
// #define MQTT_PUBLISHED      "+QMTPUB:"
// #define ERROR_RESPONSE      "ERROR"

// static const char *TAG = "EC200U_MQTT";
// char response[BUF_SIZE];

// int send_AT_command(const char* command, char* response, int response_size, int timeout_ms)
// {
//     if (command == NULL) {
//         ESP_LOGE(TAG, "INVALID PARAMETERS: command is NULL");
//         return -1;
//     }
    
//     memset(response, 0, response_size);
    
//     ESP_LOGI(TAG, "Sending AT: %s", command);
    
//     uart_write_bytes(MODEM_UART_NUM, command, strlen(command));
//     uart_write_bytes(MODEM_UART_NUM, "\r\n", 2);
//     uart_wait_tx_done(MODEM_UART_NUM, pdMS_TO_TICKS(100));
    
//     int bytes_read = uart_read_bytes(MODEM_UART_NUM, (uint8_t*)response,
//                                       response_size - 1, pdMS_TO_TICKS(timeout_ms));
    
//     if (bytes_read > 0) {
//         response[bytes_read] = '\0';
//         ESP_LOGI(TAG, "Response: %s", response);
//         return bytes_read;
//     } else {
//         ESP_LOGW(TAG, "No response");
//         return 0;
//     }
// }

// bool setup_mqtt_connection() {
//     int res;
//     res=send_AT_command("AT+QIACT?", response, sizeof(response), 5000);
//     if (res <= 0 || !strstr(response, "OK")) {
//         ESP_LOGE(TAG, "Failed to get ip_address");
//         return false;
//     }
    
//     // Step 1: Configure MQTT receive mode
//     res = send_AT_command("AT+QMTCFG=\"recv/mode\",0,0,1", response, sizeof(response), 5000);
//     if (res <= 0 || !strstr(response, "OK")) {
//         ESP_LOGE(TAG, "Failed to configure MQTT receive mode");
//         return false;
//     }
    
//     // Step 2: Open MQTT connection to HiveMQ broker
//     res = send_AT_command("AT+QMTOPEN=0,\"broker.hivemq.com\",1883", response, sizeof(response), 10000);
//     if (res <= 0 || !strstr(response, "OK")) {
//         ESP_LOGE(TAG, "Failed to open MQTT connection");
//         return false;
//     }
    
//     // Wait for connection confirmation
//     vTaskDelay(pdMS_TO_TICKS(1000));
    
//     // Step 3: Connect MQTT client with unique ID
//     res = send_AT_command("AT+QMTCONN=0,\"ss200\"", response, sizeof(response), 10000);
//     if (res <= 0 || !strstr(response, "OK")) {
//         ESP_LOGE(TAG, "Failed to connect MQTT client");
//         return false;
//     }
    
//     // Wait for connection status
//     vTaskDelay(pdMS_TO_TICKS(1000));

//     res=send_AT_command("AT+QMTPUBEX=0,0,0,0,\"sushanth/test0\",5 ",response, sizeof(response), 10000);
//     res=send_AT_command("hello",response, sizeof(response), 10000);
//     if (res <= 0 || !strstr(response, "OK")) {
//         ESP_LOGE(TAG, "Message sent");
//         return false;
//     }
    
//     // ESP_LOGI(TAG, "MQTT connection setup completed");
//     // return true;
// }

// // bool publish_mqtt_message(const char* topic, const char* message) {
// //     char command[256];
// //     snprintf(command, sizeof(command), "AT+QMTPUB=0,0,0,\"%s\",\"%s\"", topic, message);
    
// //     int res = send_AT_command(command, response, sizeof(response), 10000);
// //     if (res > 0 && strstr(response, "OK")) {
// //         ESP_LOGI(TAG, "Message published successfully");
// //         return true;
// //     } else {
// //         ESP_LOGE(TAG, "Failed to publish message: %s", response);
// //         return false;
// //     }
// // }

// void mqtt_task(void *pvParameters) {
//     // Setup MQTT connection
//     if (!setup_mqtt_connection()) {
//         ESP_LOGE(TAG, "MQTT setup failed, restarting task...");
//         vTaskDelay(pdMS_TO_TICKS(10000));
//         esp_restart();
//         return;
//     }
    
//     int message_count = 0;
    
//     // Main loop - send messages every 30 seconds
//     while (1) {
//         char message[100];
//         message_count++;
        
//         // Create different types of messages
//         if (message_count % 3 == 1) {
//             snprintf(message, sizeof(message), "Hello from ESP32-EC200U! Count: %d", message_count);
//         } else if (message_count % 3 == 2) {
//             snprintf(message, sizeof(message), "{\"device\":\"ESP32\",\"count\":%d,\"status\":\"online\"}", message_count);
//         } else {
//             snprintf(message, sizeof(message), "Test message #%d from modem", message_count);
//         }
        
//         // Publish message
//         bool success = publish_mqtt_message("ec200test", message);
        
//         if (!success) {
//             ESP_LOGW(TAG, "Publish failed, checking connection...");
            
//             // Check connection status
//             send_AT_command("AT+QMTCONN?", response, sizeof(response), 5000);
            
//             // Try to reconnect if needed
//             if (!strstr(response, "+QMTCONN: 0,3")) {
//                 ESP_LOGI(TAG, "Reconnecting MQTT...");
//                 setup_mqtt_connection();
//             }
//         }
        
//         // Wait 30 seconds before next message
//         vTaskDelay(pdMS_TO_TICKS(30000));
//     }
// }

// void app_main(void) {
//     uart_config_t uart_config = {
//         .baud_rate = 115200,
//         .data_bits = UART_DATA_8_BITS,
//         .parity    = UART_PARITY_DISABLE,
//         .stop_bits = UART_STOP_BITS_1,
//         .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
//         .source_clk = UART_SCLK_APB
//     };
    
//     uart_driver_install(MODEM_UART_NUM, BUF_SIZE * 2, 0, 0, NULL, 0);
//     uart_param_config(MODEM_UART_NUM, &uart_config);
//     uart_set_pin(MODEM_UART_NUM, MODEM_TX_PIN, MODEM_RX_PIN,
//                  UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);
    
//     // Wait for modem to initialize
//     vTaskDelay(pdMS_TO_TICKS(5000));
    
//     xTaskCreate(mqtt_task, "mqtt_task", TASK_SIZE, NULL, 5, NULL);
// } 

#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/uart.h"
#include "esp_log.h"

#define MODEM_UART_NUM      UART_NUM_1
#define MODEM_TX_PIN        4
#define MODEM_RX_PIN        5
#define BUF_SIZE            512
#define TASK_SIZE           4096

static const char *TAG = "EC200U_MQTT";
char response[BUF_SIZE];

// Send AT command and read response
int send_AT_command(const char* command, char* response, int response_size, int timeout_ms)
{
    if (command == NULL) return -1;

    memset(response, 0, response_size);

    ESP_LOGI(TAG, "Sending AT: %s", command);

    uart_write_bytes(MODEM_UART_NUM, command, strlen(command));
    uart_write_bytes(MODEM_UART_NUM, "\r\n", 2);
    uart_wait_tx_done(MODEM_UART_NUM, pdMS_TO_TICKS(100));

    int bytes_read = uart_read_bytes(MODEM_UART_NUM, (uint8_t*)response,
                                     response_size - 1, pdMS_TO_TICKS(timeout_ms));

    if (bytes_read > 0) {
        response[bytes_read] = '\0';
        ESP_LOGI(TAG, "Response: %s", response);
        return bytes_read;
    } else {
        ESP_LOGW(TAG, "No response");
        return 0;
    }
}

void mqtt_task(void *arg)
{
    int res;

    // res = send_AT_command("AT+CFUN=1,1", response, sizeof(response), 5000);
    // if (res <= 0 || !strstr(response, "OK")) {
    //     ESP_LOGE(TAG, "Failed to get IP address");
    //     vTaskDelete(NULL);
    // }



    // 1️⃣ Check IP / PDP context
    res = send_AT_command("AT+QIACT?", response, sizeof(response), 5000);
    if (res <= 0 || !strstr(response, "OK")) {
        ESP_LOGE(TAG, "Failed to get IP address");
        vTaskDelete(NULL);
    }

    // 2️⃣ Configure MQTT receive mode
    res = send_AT_command("AT+QMTCFG=\"recv/mode\",0,0,1", response, sizeof(response), 5000);
    if (res <= 0 || !strstr(response, "OK")) {
        ESP_LOGE(TAG, "Failed to configure MQTT receive mode");
        vTaskDelete(NULL);
    }

    res = send_AT_command("AT+QIACT?", response, sizeof(response), 5000);
    if (res <= 0 || !strstr(response, "OK")) {
        ESP_LOGE(TAG, "Failed to get IP address");
        vTaskDelete(NULL);
    }

    // 3️⃣ Open MQTT network
    res = send_AT_command("AT+QMTOPEN=0,\"broker.hivemq.com\",1883", response, sizeof(response), 5000);
    if (res <= 0 || !strstr(response, "OK")) {
        ESP_LOGE(TAG, "Failed to open MQTT connection");
        vTaskDelete(NULL);
    }

    vTaskDelay(pdMS_TO_TICKS(2000)); // wait for network open

    // 4️⃣ Connect MQTT client with unique ID
    res = send_AT_command("AT+QMTCONN=0,\"fc200\"", response, sizeof(response), 5000);
    if (res <= 0 || !strstr(response, "OK")) {
        ESP_LOGE(TAG, "Failed to connect MQTT client");
        vTaskDelete(NULL);
    }

    vTaskDelay(pdMS_TO_TICKS(1000)); // wait for connection


    res = send_AT_command("AT+QMTSUB=0,1,\"sushanth/test537\",0", response, sizeof(response), 5000);
    if (res <= 0 || !strstr(response, "OK")) {
        ESP_LOGE(TAG, "Failed to connect MQTT client");
        vTaskDelete(NULL);
    }

    // // 5️⃣ Publish message
    // res = send_AT_command("AT+QMTPUBEX=0,0,0,0,\"test/pass99\",5", response, sizeof(response), 5000);
    // if (res <= 0) {
    //     ESP_LOGE(TAG, "Failed to start publishing");
    //     vTaskDelete(NULL);
    // }

    // vTaskDelay(pdMS_TO_TICKS(200)); // short delay before sending payload

    // res = send_AT_command("Hello", response, sizeof(response), 5000);
    // if (res <= 0 || !strstr(response, "OK")) {
    //     ESP_LOGE(TAG, "Failed to send message");
    //     vTaskDelete(NULL);
    // }

    // ESP_LOGI(TAG, "Message sent successfully!");

    vTaskDelete(NULL);
}

void app_main()
{
    // UART configuration
    uart_config_t uart_config = {
        .baud_rate = 115200,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_APB,
    };
    uart_driver_install(MODEM_UART_NUM, BUF_SIZE * 2, 0, 0, NULL, 0);
    uart_param_config(MODEM_UART_NUM, &uart_config);
    uart_set_pin(MODEM_UART_NUM, MODEM_TX_PIN, MODEM_RX_PIN, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);

    xTaskCreate(mqtt_task, "mqtt_task", TASK_SIZE, NULL, 5, NULL);
}

