#include <esp_now.h>
#include <WiFi.h>

#define RED_LED 23
#define YELLOW_LED 22
#define GREEN_LED 21

typedef struct struct_message {
  char color[10];
  int timeLeft;
} struct_message;

struct_message msg;

// ✅ Receiver ESP32 MAC address (Car ESP32)
uint8_t receiverAddress[] = {0xB4, 0x8A, 0x0A, 0xB2, 0x8D, 0xE0};

// Duration of each light in seconds
const int greenTime = 10;
const int yellowTime = 3;
const int redTime = 7;

void setup() {
  Serial.begin(115200);

  pinMode(RED_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);

  // Initialize Wi-Fi in STA mode (needed for ESP-NOW)
  WiFi.mode(WIFI_STA);

  // Initialize ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW initialization failed!");
    return;
  }

  // Register peer info
  esp_now_peer_info_t peerInfo;
  memcpy(peerInfo.peer_addr, receiverAddress, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Failed to add peer");
    return;
  }

  Serial.println("✅ Traffic Light ESP32 Ready!");
  Serial.print("Connected to Receiver: ");
  for (int i = 0; i < 6; i++) {
    Serial.printf("%02X", receiverAddress[i]);
    if (i < 5) Serial.print(":");
  }
  Serial.println();
}

void sendData(const char* color, int timeLeft) {
  strcpy(msg.color, color);
  msg.timeLeft = timeLeft;
  esp_err_t result = esp_now_send(receiverAddress, (uint8_t*)&msg, sizeof(msg));

  if (result == ESP_OK) {
    Serial.printf("📤 Sent → Color: %s | Time Left: %d s\n", msg.color, msg.timeLeft);
  } else {
    Serial.println("❌ Error sending data!");
  }
}

void loop() {
  // GREEN light
  digitalWrite(GREEN_LED, HIGH);
  digitalWrite(YELLOW_LED, LOW);
  digitalWrite(RED_LED, LOW);
  for (int t = greenTime; t > 0; t--) {
    sendData("GREEN", t);
    delay(1000);
  }

  // YELLOW light
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(YELLOW_LED, HIGH);
  digitalWrite(RED_LED, LOW);
  for (int t = yellowTime; t > 0; t--) {
    sendData("YELLOW", t);
    delay(1000);
  }

  // RED light
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(YELLOW_LED, LOW);
  digitalWrite(RED_LED, HIGH);
  for (int t = redTime; t > 0; t--) {
    sendData("RED", t);
    delay(1000);
  }
}