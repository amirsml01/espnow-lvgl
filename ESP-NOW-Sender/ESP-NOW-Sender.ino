/**
 * ESP-NOW Sender Sketch (Arduino IDE)
 *
 * Sends a structured message to a receiver ESP32 every 2 seconds.
 * Update RECEIVER_MAC with the MAC address of your receiver board
 * (use the GetMACaddress sketch to find it).
 */

#include <esp_now.h>
#include <WiFi.h>

// MAC address of the receiver board
uint8_t RECEIVER_MAC[] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

// Data structure to send — must match the receiver's definition
typedef struct Message {
  int   id;
  float temperature;
  float humidity;
  int   counter;
} Message;

Message outgoing;
int msgCounter = 0;

// Callback invoked after each send attempt
void onDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  Serial.print("Send status: ");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Success" : "Fail");
}

void setup() {
  Serial.begin(115200);

  WiFi.mode(WIFI_STA);
  Serial.print("Sender MAC: ");
  Serial.println(WiFi.macAddress());

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW init failed");
    return;
  }

  esp_now_register_send_cb(onDataSent);

  // Register the receiver as a peer
  esp_now_peer_info_t peer = {};
  memcpy(peer.peer_addr, RECEIVER_MAC, 6);
  peer.channel = 0;
  peer.encrypt = false;

  if (esp_now_add_peer(&peer) != ESP_OK) {
    Serial.println("Failed to add peer");
    return;
  }

  Serial.println("ESP-NOW sender ready");
}

void loop() {
  // Populate the message (replace with real sensor reads as needed)
  outgoing.id          = 1;
  outgoing.temperature = 22.5f;
  outgoing.humidity    = 55.0f;
  outgoing.counter     = msgCounter++;

  esp_err_t result = esp_now_send(RECEIVER_MAC, (uint8_t *)&outgoing, sizeof(outgoing));
  if (result != ESP_OK) {
    Serial.println("esp_now_send error");
  }

  delay(2000);
}
