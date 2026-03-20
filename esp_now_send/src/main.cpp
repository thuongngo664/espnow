#include <Arduino.h>
#include <esp_now.h>
#include <WiFi.h>

// Struct phải giống sender
typedef struct {
  float temperature;
  float humidity;
} Message;

Message incomingData;

// Hàm nhận dữ liệu
void onReceive(const esp_now_recv_info_t *info, const uint8_t *data, int len) {
  memcpy(&incomingData, data, sizeof(incomingData));

  Serial.print("Temp: ");
  Serial.print(incomingData.temperature);
  Serial.print(" °C | Hum: ");
  Serial.print(incomingData.humidity);
  Serial.println(" %");
}

void setup() {
  Serial.begin(115200);

  // Bắt buộc
  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW init failed");
    return;
  }

  // Đăng ký nhận dữ liệu
  esp_now_register_recv_cb(onReceive);
}

void loop() {
  // Không cần code ở đây
}