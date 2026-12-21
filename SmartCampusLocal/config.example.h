#pragma once
#include <stdint.h>

// Copy to config.h before flashing; never commit config.h.
constexpr char WIFI_SSID[] = "YOUR_WIFI_SSID";
constexpr char WIFI_PASS[] = "YOUR_WIFI_PASSWORD";

constexpr char AP_SSID[]   = "SmartCampus-Paper";
constexpr char AP_PASS[]   = "CHANGE_ME";

constexpr char DEVICE_ID[]     = "node-paper-1";
constexpr char ITEM_CATEGORY[] = "paper";
constexpr char MDNS_HOST[]     = "node-paper-1";
constexpr char ITEM_NAME[]     = "TUVALET KAĞIDI";
constexpr char LOCATION[]      = "Mühendislik Fakültesi / Tuvalet Kağıdı";

constexpr char BOT_TOKEN[] = "";
constexpr char CHAT_ID[]   = "";

constexpr int SENSOR_MODE                 = 0; // 0=VL53L0X, 1=XKC-Y25, 2=Dual
constexpr int I2C_SDA_PIN                 = 8;
constexpr int I2C_SCL_PIN                 = 9;
constexpr int VL53L0X_XSHUT_PIN           = 5; // -1 disables power gating
constexpr int THRESHOLD_FULL_MM           = 70;
constexpr int THRESHOLD_EMPTY_MM          = 130;
constexpr int LIQUID_SENSOR_PIN           = -1;
constexpr int LIQUID_POWER_PIN            = -1;
constexpr bool LIQUID_USE_INTERNAL_PULLUP = false;
constexpr bool LIQUID_DETECTED_HIGH       = true;

constexpr uint32_t SLEEP_MINUTES       = 15;
constexpr int ALARM_CONFIRM_SAMPLES    = 1;
constexpr uint32_t LOCAL_WEB_WINDOW_MS = 0;

constexpr char DASHBOARD_PUSH_URL[] = "http://192.168.1.50:8080/api/push";

constexpr bool USE_STATIC_IP     = false;
constexpr uint8_t STATIC_IP[4]   = {192, 168, 1, 201};
constexpr uint8_t GATEWAY_IP[4]  = {192, 168, 1, 1};
constexpr uint8_t SUBNET_MASK[4] = {255, 255, 255, 0};
constexpr uint8_t DNS_IP[4]      = {8, 8, 8, 8};
