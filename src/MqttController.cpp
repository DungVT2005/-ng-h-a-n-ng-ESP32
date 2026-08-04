#include "MqttController.h"
#include "Global.h"

MqttController::MqttController() {
    client = new PubSubClient(espClient);
}

void MqttController::begin(const char* broker, int port, Menu* m, BaoThuc* b, Timer* t, Stopwatch* s, Clock* c) {
    menuPtr = m; btPtr = b; tmrPtr = t; swPtr = s; clkPtr = c;
    
    client->setServer(broker, port);
    
    // Đăng ký callback khi có tin nhắn từ điện thoại gửi xuống
    client->setCallback([this](char* topic, byte* payload, unsigned int length) {
        this->callback(topic, payload, length);
    });
}

// Hàm duy trì kết nối và tự động kết nối lại nếu rớt mạng
void MqttController::loop() {
    if (!client->connected()) {
        Serial.print("Dang ket noi MQTT...");
        // Tạo Client ID ngẫu nhiên
        String clientId = "ESP32Client-" + String(random(0, 0xffff), HEX);
        
        // Kết nối vào Broker không cần user/pass (dùng cho Public Broker test nhanh)
        if (client->connect(clientId.c_str())) {
            Serial.println("DA KET NOI MQTT CLOUD!");
            client->subscribe(topic_cmd); // Lắng nghe lệnh điều khiển
        } else {
            Serial.print("Loi, rc=");
            Serial.println(client->state());
            vTaskDelay(pdMS_TO_TICKS(5000)); // Đợi 5s rồi thử lại
        }
    }
    client->loop();
}

// Xử lý khi nhận được lệnh từ điện thoại
void MqttController::callback(char* topic, byte* payload, unsigned int length) {
    if (String(topic) == topic_cmd) {
        payload[length] = '\0'; // Kết thúc chuỗi
        String cmd = String((char*)payload);
        Serial.print("[MQTT Lệnh Nhận Được]: "); Serial.println(cmd);
        
        // Đẩy thẳng vào Menu để xử lý!
        menuPtr->processCommand(cmd, *btPtr, *tmrPtr, *swPtr);
    }
}

// Đẩy dữ liệu lên điện thoại (App Dashboard)
void MqttController::broadcastStatus() {
    if (!client->connected()) return;

    // Gửi từng thông số lên các Topic riêng biệt để App dễ vẽ biểu đồ
    client->publish(topic_time, clkPtr->getTimeStr().c_str());
    client->publish(topic_temp, String(currentTemp, 1).c_str());
    client->publish(topic_hum, String(currentHum, 1).c_str());
    client->publish(topic_bpm, String(currentBPM, 1).c_str());
}