#include "BluetoothSerial.h"

#define Relay_1   13
#define Relay_2   12
#define Relay_3   14
#define Relay_4   27
#define Relay_5   26
#define Relay_6   25
#define Relay_7   33
#define Relay_8   32
#define Relay_9   16
uint16_t relayFlags = 0b000000000;  // Mỗi bit đánh dấu 1 relay (bit 0 = relay 1)

BluetoothSerial SerialBT;
void btCallback(esp_spp_cb_event_t event, esp_spp_cb_param_t *param);
void sendRelayStatus();

void setup() {
  Serial.begin(115200);
  SerialBT.begin("ESP32-Relay"); // Tên thiết bị bluetooth ESP32
  SerialBT.register_callback(btCallback);
  int relays[] = {Relay_1, Relay_2, Relay_3, Relay_4, Relay_5, Relay_6, Relay_7, Relay_8, Relay_9};
  for (int i = 0; i < 9; i++) {
    pinMode(relays[i], OUTPUT);
    digitalWrite(relays[i], HIGH);  // Tắt hết relay (kích âm)
  }

  Serial.println("Bluetooth started. Waiting for commands...");
}

void loop() {
  if (SerialBT.available()) {
    String message = SerialBT.readStringUntil('\n');
    message.trim();
    Serial.println("Received: " + message);
    Relay_Callback(message);
    Serial.println(relayFlags, BIN);
  }
}

void sendRelayStatus() {
  char buffer[10];  // 9 bits + null terminator
  for (int i = 8; i >= 0; i--) {
    buffer[8 - i] = (relayFlags & (1 << i)) ? '1' : '0';
  }
  buffer[9] = '\0';
  SerialBT.println(buffer);  // Gửi qua Bluetooth
  Serial.println(buffer);    // In ra serial để kiểm tra
}

void btCallback(esp_spp_cb_event_t event, esp_spp_cb_param_t *param){
  if (event == ESP_SPP_SRV_OPEN_EVT) {
    Serial.println("Bluetooth connected!");
    delay(500);
    sendRelayStatus();
  }
}
// Xử lý lệnh điều khiển
void Relay_Callback(String message){
  if (message == "RELAY 1 ON"){
    digitalWrite(Relay_1, LOW);
    relayFlags |= (1 << 0);
    sendRelayStatus();
  } 
  else if (message == "RELAY 1 OFF"){
    digitalWrite(Relay_1, HIGH);
    relayFlags &= ~(1 << 0);
    sendRelayStatus();
  }
//Relay 2

  else if (message == "RELAY 2 ON"){
    digitalWrite(Relay_2, LOW);
    relayFlags |= (1 << 1);
    sendRelayStatus();
  } 
  else if (message == "RELAY 2 OFF"){
    digitalWrite(Relay_2, HIGH);
    relayFlags &= ~(1 << 1);
    sendRelayStatus();
  } 

  //Relay 3
  else if (message == "RELAY 3 ON"){
    digitalWrite(Relay_3, LOW);
    relayFlags |= (1 << 2);
    sendRelayStatus();
  } 
  else if (message == "RELAY 3 OFF"){
    digitalWrite(Relay_3, HIGH);
    relayFlags &= ~(1 << 2);
    sendRelayStatus();
  } 
  //Relay 4
  else if (message == "RELAY 4 ON"){
    digitalWrite(Relay_4, LOW);
    relayFlags |= (1 << 3);
    sendRelayStatus();
  } 
  else if (message == "RELAY 4 OFF"){
    digitalWrite(Relay_4, HIGH);
    relayFlags &= ~(1 << 3);
    sendRelayStatus();
  } 
  //Relay 5
  else if (message == "RELAY 5 ON"){
    digitalWrite(Relay_5, LOW);
    relayFlags |= (1 << 4);
    sendRelayStatus();
  } 
  else if (message == "RELAY 5 OFF"){
    digitalWrite(Relay_5, HIGH);
    relayFlags &= ~(1 << 4);
    sendRelayStatus();
  } 
  //Relay 6
  else if (message == "RELAY 6 ON"){
    digitalWrite(Relay_6, LOW);
    relayFlags |= (1 << 5);
    sendRelayStatus();
  } 
  else if (message == "RELAY 6 OFF"){
    digitalWrite(Relay_6, HIGH);
    relayFlags &= ~(1 << 5);
    sendRelayStatus();
  } 
  //Relay 7
  else if (message == "RELAY 7 ON"){
    digitalWrite(Relay_7, LOW);
    relayFlags |= (1 << 6);
    sendRelayStatus();
  } 
  else if (message == "RELAY 7 OFF"){
    digitalWrite(Relay_7, HIGH);
    relayFlags &= ~(1 << 6);
    sendRelayStatus();
  } 
  //Relay 8
  else if (message == "RELAY 8 ON"){
    digitalWrite(Relay_8, LOW);
    relayFlags |= (1 << 7);
    sendRelayStatus();
  } 
  else if (message == "RELAY 8 OFF"){
    digitalWrite(Relay_8, HIGH);
    relayFlags &= ~(1 << 7);
    sendRelayStatus();
  } 
  //Relay 9
  else if (message == "RELAY 9 ON"){
    digitalWrite(Relay_9, LOW);
    relayFlags |= (1 << 8);
    sendRelayStatus();
  } 
  else if (message == "RELAY 9 OFF"){
    digitalWrite(Relay_9, HIGH);
    relayFlags &= ~(1 << 8);
    sendRelayStatus();
  } 
  else if (message == "RELAY ALL OFF"){
    digitalWrite(Relay_9, HIGH);
    digitalWrite(Relay_8, HIGH);
    digitalWrite(Relay_7, HIGH);
    digitalWrite(Relay_6, HIGH);
    digitalWrite(Relay_5, HIGH);
    digitalWrite(Relay_4, HIGH);
    digitalWrite(Relay_3, HIGH);
    digitalWrite(Relay_2, HIGH);
    digitalWrite(Relay_1, HIGH);
    relayFlags = 0b000000000;
    sendRelayStatus();
  } 
  else if (message == "RELAY ALL ON"){
    digitalWrite(Relay_1, LOW);
    digitalWrite(Relay_2, LOW);
    digitalWrite(Relay_3, LOW);
    digitalWrite(Relay_4, LOW);
    digitalWrite(Relay_5, LOW);
    digitalWrite(Relay_6, LOW);
    digitalWrite(Relay_7, LOW);
    digitalWrite(Relay_8, LOW);
    digitalWrite(Relay_9, LOW);
    relayFlags = 0b111111111;
    sendRelayStatus();
  }
  else {
    Serial.println("Unknown command");
    SerialBT.println("Unknown command: " + message);
  }
}