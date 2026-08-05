#include "WiFiManager.h"

IPAddress local_IP(192, 168, 1, 20);   // IP cố định bạn muốn gán cho ESP32
IPAddress gateway(192, 168, 1, 1);     // IP của cục phát Wi-Fi
IPAddress subnet(255, 255, 255, 0);
IPAddress primaryDNS(8, 8, 8, 8);      // DNS của Google để ra Internet mượt hơn

void WiFiManager::connect(const char* ssid, const char* pass) {
    // 2. Ép cấu hình IP tĩnh trước khi gọi hàm begin()
    if (!WiFi.config(local_IP, gateway, subnet, primaryDNS)) {
        Serial.println("Loi cau hinh IP Tinh!");
    }
    
    WiFi.begin(ssid, pass);
    while (WiFi.status() != WL_CONNECTED) { 
        delay(500); 
        Serial.print(".");
    }
    Serial.print("\n=> WI-FI DA KET NOI! IP CUA ESP32 LA: ");
    Serial.println(WiFi.localIP());
}

bool WiFiManager::isConnected() { 
    return WiFi.status() == WL_CONNECTED; 
}