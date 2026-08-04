#ifndef MQTT_CONTROLLER_H
#define MQTT_CONTROLLER_H

#include <WiFi.h>
#include <PubSubClient.h>
#include "Menu.h"
#include "BaoThuc.h"
#include "Timer.h"
#include "Stopwatch.h"
#include "Clock.h"

class MqttController {
private:
    WiFiClient espClient;
    PubSubClient* client;
    Menu* menuPtr;
    BaoThuc* btPtr;
    Timer* tmrPtr;
    Stopwatch* swPtr;
    Clock* clkPtr;
    
    // Các topic để gửi/nhận
    const char* topic_cmd = "tridungclock/command";
    const char* topic_temp = "tridungclock/temp";
    const char* topic_hum = "tridungclock/hum";
    const char* topic_bpm = "tridungclock/bpm";
    const char* topic_time = "tridungclock/time";

public:
    MqttController();
    void begin(const char* broker, int port, Menu* m, BaoThuc* b, Timer* t, Stopwatch* s, Clock* c);
    void loop(); // Hàm duy trì kết nối
    void broadcastStatus();
    void callback(char* topic, byte* payload, unsigned int length);
};

#endif