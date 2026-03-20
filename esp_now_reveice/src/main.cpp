#include <Arduino.h>
#include <esp_now.h>
#include <WiFi.h>
#include <DHT.h>

#define DHTPIN 4
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

// MAC RECEIVER
uint8_t receiverMac[] = {0x88, 0x57, 0x21, 0x79, 0x82, 0xC4};

typedef struct {
  float temperature;
  float humidity;
} Message;

Message data;

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);

  dht.begin();

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW init failed");
    return;
  }

  esp_now_peer_info_t peer;
  memcpy(peer.peer_addr, receiverMac, 6);
  peer.channel = 0;
  peer.encrypt = false;

  esp_now_add_peer(&peer);
}

void loop() {
  data.temperature = dht.readTemperature();
  data.humidity = dht.readHumidity();

  if (isnan(data.temperature) || isnan(data.humidity)) {
    Serial.println("DHT error");
    delay(2000);
    return;
  }

  esp_now_send(receiverMac, (uint8_t *)&data, sizeof(data));

  Serial.print("Sent -> Temp: ");
  Serial.print(data.temperature);
  Serial.print(" | Hum: ");
  Serial.println(data.humidity);

  delay(2000);
}