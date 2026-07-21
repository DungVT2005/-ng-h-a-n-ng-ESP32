#ifndef WEB_CONTROLLER_H
#define WEB_CONTROLLER_H

#include <ESPAsyncWebServer.h>
#include "Menu.h"
#include "BaoThuc.h"
#include "Timer.h"
#include "Stopwatch.h"
#include "Clock.h"

class WebController {
private:
    AsyncWebServer* server;
    AsyncWebSocket* ws;
    Menu* menuPtr;
    BaoThuc* btPtr;
    Timer* tmrPtr;
    Stopwatch* swPtr;
    Clock* clkPtr;
    void handleWebSocketMessage(void *arg, uint8_t *data, size_t len);

public:
    WebController(int port = 80);
    void begin(Menu* m, BaoThuc* b, Timer* t, Stopwatch* s, Clock* c);
    void broadcastStatus();
};

#endif