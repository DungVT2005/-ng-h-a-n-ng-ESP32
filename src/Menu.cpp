#include "Menu.h"
#include "Global.h"

void Menu::showMenu() {
    Serial.println("\n===== MENU LUA CHON =====");
    Serial.println("0: Clock");
    Serial.println("1: Alarm");
    Serial.println("2: Timer");
    Serial.println("3: Stopwatch");
    Serial.println("4: Nhiet do & Do am (DHT22)");
    Serial.println("5: Nhip tim (MAX30102)");
}
void Menu::printModeInstructions(int mode){
    Serial.printf("\n=> DA CHUYEN SANG MODE %d\n", currentMode);
        Serial.println("-------------------------");
        
        // Hiển thị hướng dẫn nhập  cho từng chức năng
        if (currentMode == 1) Serial.println("=> Nhap gio bao thuc (HH:MM), chon c de kiem tra ");
        else if (currentMode == 2) Serial.println("=> Nhap so phut hen gio: ");
        else if (currentMode == 3) Serial.println("=> Nhap 'b' de Bat/Dung, 'r' de Reset");
    
}
void Menu::processCommand(String input, BaoThuc &bt, Timer &tmr, Stopwatch &sw) {
    input.trim();
    if (input.length() == 0) return;

    // Tắt chuông (ưu tiên cao nhất)
    if (input == "s" || input == "S") {
        isAlarmActive = false; isTimerActive = false;
        Serial.println("\n[DA TAT CHUONG]");
        return;
    }

    // Mở Menu
    if (input == "m" || input == "M") {
        isMenuOpen = true;
        showMenu();
        return;
    }

    // Chọn Mode từ Menu (0 - 5)
   if (input.length() == 2 && (input[0] == 'm' || input[0] == 'M') && input[1] >= '0' && input[1] <= '5') {
        currentMode = input[1] - '0';
        isMenuOpen = false;
        printModeInstructions(currentMode);
        return;
    }

    //  Gõ phím 0 -> 5 CHỈ đổi Mode khi đang mở Menu trên Serial (isMenuOpen == true)
    if (isMenuOpen && input.length() == 1 && input[0] >= '0' && input[0] <= '5') {
        currentMode = input[0] - '0';
        isMenuOpen = false;
        printModeInstructions(currentMode);
        return;
    }

    // Xử lý logic theo Mode hiện tại
    if (!isMenuOpen) {
        if (currentMode == 1) { // Mode Alarm
            if (input == "c" || input == "C") {
                if (bt.isSet()) {
                    Serial.println("\n--- KIEM TRA BAO THUC ---");
                    Serial.printf("=> Dang bat bao thuc luc: %02d:%02d, an d de xoa\n", bt.getHour(), bt.getMin());
                } else {
                    Serial.println("\n=> CHUA CO bao thuc nao.");
                }
                return;
            }
            if (input == "d" || input == "D") {
                bt.set(-1, -1);
                Serial.println("\n[DA XOA BAO THUC]");
                return;
            }
            // Nhập HH:MM
            int delim = input.indexOf(':');
            if (delim > 0) {
                String sHour = input.substring(0, delim);
                String sMin = input.substring(delim + 1);
                sHour.trim(); sMin.trim();
                if (sHour.length() > 0 && sMin.length() > 0) {
                    int h = sHour.toInt(); int m = sMin.toInt();
                    if (h >= 0 && h < 24 && m >= 0 && m < 60) {
                        bt.set(h, m);
                        Serial.printf("=> DA DAT BAO THUC LUC %02d:%02d\n", h, m);
                    } else { Serial.println("=> LOI: Gio (0-23), Phut (0-59)!"); }
                }
            } else { Serial.println("=> HUONG DAN: Nhap HH:MM de dat bao thuc."); }
        }
        else if (currentMode == 2) { // Setup Timer
            int mins = input.toInt();
            if (mins > 0) {
                tmr.set(mins * 60);
                Serial.printf("=> DA DAT TIMER %d PHUT\n", mins);
            }
        }
        else if (currentMode == 3) { // Control Stopwatch
            if (input == "b" || input == "B") {
                if (sw.isRunning()) sw.stop(); else sw.start();
            } else if (input == "r" || input == "R") {
                sw.reset(); Serial.println("=> DA RESET STOPWATCH");
            }
        }
    }
}

// Hàm handleInput cũ giờ cực kỳ gọn:
void Menu::handleInput(BaoThuc &bt, Timer &tmr, Stopwatch &sw) {
    if (Serial.available()) {
        String input = Serial.readStringUntil('\n');
        processCommand(input, bt, tmr, sw);
    }
}