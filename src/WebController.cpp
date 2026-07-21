#include "WebController.h"
#include "Global.h"

// Giao diện HTML/CSS/JS nhúng thẳng vào Flash
const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE HTML><html>
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Đồng Hồ Đa Năng ESP32</title>
  <style>
    body { font-family: Arial, sans-serif; background: #1a1a1a; color: #fff; margin: 0; padding: 15px; text-align: center; }
    h2 { color: #00ffcc; margin-bottom: 5px; }
    .card { background: #2d2d2d; border-radius: 10px; padding: 15px; margin: 10px auto; max-width: 450px; box-shadow: 0 4px 8px rgba(0,0,0,0.3); }
    .status-grid { display: grid; grid-template-columns: 1fr 1fr; gap: 10px; font-size: 1.1em; }
    .val { font-size: 1.4em; font-weight: bold; color: #ffcc00; }
    .btn-grid { display: grid; grid-template-columns: repeat(3, 1fr); gap: 8px; margin-top: 10px; }
    button { background: #3d3d3d; color: #fff; border: 1px solid #555; padding: 12px 5px; border-radius: 8px; font-size: 0.95em; cursor: pointer; transition: 0.2s; }
    button:hover, button:active { background: #00ffcc; color: #000; font-weight: bold; }
    .btn-danger { background: #d32f2f; border-color: #f44336; }
    .btn-danger:hover { background: #ff6659; color: #fff; }
    .input-group { display: flex; gap: 8px; margin-top: 10px; justify-content: center; }
    input { width: 100px; padding: 8px; border-radius: 5px; border: none; text-align: center; font-size: 1em; }
    .alert { color: #ff4444; font-weight: bold; min-height: 20px; margin-top: 5px; }
    .mode-tag { background: #444; padding: 4px 8px; border-radius: 4px; color: #00ffcc; display: inline-block; margin-bottom: 10px;}
  </style>
</head>
<body>
  <h2>⌚ ESP32 SMART CLOCK</h2>
  <div class="mode-tag" id="mode-str">Mode 0: Clock</div>
  
  <div class="card">
    <div class="status-grid">
      <div>⏰ Thời gian<br><span class="val" id="time">--:--:--</span></div>
      <div>📅 Ngày<br><span class="val" id="date">--/--/--</span></div>
      <div>🌡️ Nhiệt độ<br><span class="val" id="temp">--°C</span></div>
      <div>💧 Độ ẩm<br><span class="val" id="hum">--%</span></div>
      <div style="grid-column: span 2;">❤️ Nhịp tim (MAX30102)<br><span class="val" style="color:#ff4444; font-size:1.8em;" id="bpm">-- BPM</span></div>
    </div>
    <div class="alert" id="alert-msg"></div>
  </div>

  <div class="card">
    <h3>📺 ĐỔI CHẾ ĐỘ HIỂN THỊ (MODE)</h3>
    <div class="btn-grid">
      <button onclick="sendCmd('M0')">0. Xem Giờ</button>
      <button onclick="sendCmd('M1')">1. Báo Thức</button>
      <button onclick="sendCmd('M2')">2. Timer</button>
      <button onclick="sendCmd('M3')">3. Stopwatch</button>
      <button onclick="sendCmd('M4')">4. Nhiệt/Ẩm</button>
      <button onclick="sendCmd('M5')">5. Nhịp Tim</button>
    </div>
    <button class="btn-danger" style="width: 100%; margin-top: 10px; padding: 15px;" onclick="sendCmd('s')">🔕 TẮT CHUÔNG / ALARM (S)</button>
  </div>

  <div class="card">
    <h3>⚙️ ĐIỀU KHIỂN & NHẬP LIỆU</h3>
    
    <div><strong>1. Đặt Báo Thức (HH:MM):</strong></div>
    <div class="input-group">
      <input type="text" id="alarm-in" placeholder="07:30">
      <button onclick="sendAlarm()">Đặt Báo Thức</button>
    </div>
    <div class="input-group">
      <button onclick="sendCmd('c')">🔍 Kiểm tra Alarm (C)</button>
      <button onclick="sendCmd('d')">❌ Xóa Alarm (D)</button>
    </div>
    <hr style="border-color: #444; margin: 15px 0;">

    <div><strong>2. Đặt Hẹn Giờ Timer (Phút):</strong></div>
    <div class="input-group">
      <input type="number" id="timer-in" placeholder="15">
      <button onclick="sendTimer()">Bắt đầu Timer</button>
    </div>
    <hr style="border-color: #444; margin: 15px 0;">

    <div><strong>3. Bấm Giờ Stopwatch:</strong></div>
    <div class="input-group">
      <button onclick="sendCmd('b')" style="flex:1;">⏯️ Bắt đầu / Dừng (B)</button>
      <button onclick="sendCmd('r')" style="flex:1;">🔄 Reset (R)</button>
    </div>
  </div>

<script>
  var gateway = `ws://${window.location.hostname}/ws`;
  var websocket;
  const modes = ["0: Xem Giờ", "1: Báo Thức", "2: Timer", "3: Stopwatch", "4: Nhiệt độ & Độ ẩm", "5: Nhịp Tim"];

  function initWebSocket() {
    websocket = new WebSocket(gateway);
    websocket.onmessage = function(event) {
      var data = JSON.parse(event.data);
      document.getElementById('time').innerText = data.time;
      document.getElementById('date').innerText = data.date;
      document.getElementById('temp').innerText = data.temp + "°C";
      document.getElementById('hum').innerText = data.hum + "%";
      document.getElementById('bpm').innerText = data.bpm + " BPM";
      document.getElementById('mode-str').innerText = "Mode " + modes[data.mode];
      
      var alertBox = document.getElementById('alert-msg');
      if(data.alarm_active) alertBox.innerText = "⚠️ ĐANG REO CHUÔNG BÁO THỨC! ⚠️";
      else if(data.timer_active) alertBox.innerText = "⚠️ HẾT GIỜ TIMER! ⚠️";
      else alertBox.innerText = "";
    };
    websocket.onclose = function() { setTimeout(initWebSocket, 2000); };
  }

  function sendCmd(cmd) { websocket.send(cmd); }
  
  function sendAlarm() {
    var val = document.getElementById('alarm-in').value;
    if(val) {
      sendCmd('M1'); // Chuyển sang mode 1 trước
      setTimeout(() => { sendCmd(val); }, 100); // Gửi chuỗi HH:MM
    }
  }

  function sendTimer() {
    var val = document.getElementById('timer-in').value;
    if(val > 0) {
      sendCmd('M2'); // Chuyển sang mode 2 trước
      setTimeout(() => { sendCmd(val); }, 100); // Gửi số phút
    }
  }

  window.addEventListener('load', initWebSocket);
</script>
</body></html>
)rawliteral";

WebController::WebController(int port) {
    server = new AsyncWebServer(port);
    ws = new AsyncWebSocket("/ws");
}

void WebController::begin(Menu* m, BaoThuc* b, Timer* t, Stopwatch* s, Clock* c) {
    menuPtr = m; btPtr = b; tmrPtr = t; swPtr = s; clkPtr = c;

    ws->onEvent([this](AsyncWebSocket *server, AsyncWebSocketClient *client, AwsEventType type, void *arg, uint8_t *data, size_t len){
        if (type == WS_EVT_DATA) {
            this->handleWebSocketMessage(arg, data, len);
        }
    });

    server->addHandler(ws);
    server->on("/", HTTP_GET, [](AsyncWebServerRequest *request){
        request->send_P(200, "text/html", INDEX_HTML);
    });

    server->begin();
    Serial.println("=> WEB SERVER & WEBSOCKET DA KHOI DONG!");
}

// Khi có lệnh từ giao diện Web gửi xuống -> truyền thẳng vào Menu::processCommand
void WebController::handleWebSocketMessage(void *arg, uint8_t *data, size_t len) {
    AwsFrameInfo *info = (AwsFrameInfo*)arg;
    if (info->final && info->index == 0 && info->len == len && info->opcode == WS_TEXT) {
        data[len] = 0; // Thêm ký tự kết thúc chuỗi
        String cmd = String((char*)data);
        Serial.print("[WEB CMD]: "); Serial.println(cmd);
        
        // Gọi hàm xử lý lệnh giống hệt Serial!
        menuPtr->processCommand(cmd, *btPtr, *tmrPtr, *swPtr);
    }
}

// Bắn JSON trạng thái lên trình duyệt mỗi giây
void WebController::broadcastStatus() {
    if (ws->count() == 0) return; // Không có máy nào truy cập web thì khỏi gửi cho nhẹ vi xử lý

    String json = "{";
    json += "\"time\":\"" + clkPtr->getTimeStr() + "\",";
    json += "\"date\":\"" + clkPtr->getDateStr() + "\",";
    json += "\"temp\":" + String(currentTemp, 1) + ",";
    json += "\"hum\":" + String(currentHum, 1) + ",";
    json += "\"bpm\":" + String(currentBPM, 1) + ",";
    json += "\"mode\":" + String(currentMode) + ",";
    json += "\"alarm_active\":" + String(isAlarmActive ? "true" : "false") + ",";
    json += "\"timer_active\":" + String(isTimerActive ? "true" : "false");
    json += "}";

    ws->textAll(json);
}