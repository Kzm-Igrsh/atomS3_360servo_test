#include <M5Unified.h>
#include <ESP32Servo.h>

Servo servo360;
const int SERVO_PIN = 5; // G5ピン

void setup() {
  auto cfg = M5.config();
  M5.begin(cfg);
  
  M5.Display.clear();
  M5.Display.setTextSize(2);
  M5.Display.println("360 Servo Test");
  M5.Display.println("start...");
  
  // サーボ初期化
  servo360.setPeriodHertz(50);
  servo360.attach(SERVO_PIN, 500, 2400);
  servo360.write(90); // 停止位置
  
  delay(2000);
}

void loop() {
  M5.update();
  
  M5.Display.clear();
  M5.Display.println("Forward test:");
  
  // 正転：90度から徐々に速度を上げる（90→180）
  for(int speed = 95; speed <= 180; speed += 5) {
    M5.Display.clear();
    M5.Display.printf("Forward\n");
    M5.Display.printf("Speed: %d\n", speed - 90);
    M5.Display.printf("Value: %d", speed);
    
    servo360.write(speed);
    delay(1000); // 各速度を1秒キープ
  }
  
  // 停止
  servo360.write(90);
  M5.Display.clear();
  M5.Display.println("Stop");
  delay(2000);
  
  M5.Display.clear();
  M5.Display.println("Reverse test:");
  
  // 逆転：90度から徐々に速度を上げる（90→0）
  for(int speed = 85; speed >= 0; speed -= 5) {
    M5.Display.clear();
    M5.Display.printf("Reverse\n");
    M5.Display.printf("Speed: %d\n", 90 - speed);
    M5.Display.printf("Value: %d", speed);
    
    servo360.write(speed);
    delay(1000); // 各速度を1秒キープ
  }
  
  // 停止
  servo360.write(90);
  M5.Display.clear();
  M5.Display.println("Stop");
  delay(2000);
}