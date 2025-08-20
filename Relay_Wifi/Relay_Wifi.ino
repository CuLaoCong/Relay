#include <ArduinoJson.h>
#include <PubSubClient.h>
#include <WiFiClientSecure.h>
#include <WiFi.h>

#define Relay_1   13
#define Relay_2   12
#define Relay_3   14
#define Relay_4   27
#define Relay_5   26
#define Relay_6   25
#define Relay_7   33
#define Relay_8   32
#define Relay_9   16
const char *ssid = "laohac91";          // Change this to your WiFi SSID
const char *password = "998899889988";  // Change this to your WiFi password'

const char* mqtt_server = "17e05185f73d476082002d90e2c4b847.s1.eu.hivemq.cloud";
const int mqtt_port = 8883;
const char* mqtt_username = "longsocute"; //User
const char* mqtt_password = "Long1532004"; //Password

WiFiClientSecure espClient;
PubSubClient client(espClient);

unsigned long lastMsg = 0;
#define MSG_BUFFER_SIZE (50)
char msg[MSG_BUFFER_SIZE];

void reconnect();
void callback(char* topic, byte* payload, unsigned int length);
void publishMessage(const char* topic, String payload, boolean retained);
void Relay_Callback(String message);



void setup() {
  Serial.begin(9600);
  while(!Serial) delay(1);
  pinMode(Relay_1, OUTPUT);
  digitalWrite(Relay_1, HIGH); 
  pinMode(Relay_2, OUTPUT);
  digitalWrite(Relay_2, HIGH); 
  pinMode(Relay_3, OUTPUT);
  digitalWrite(Relay_3, HIGH); 
  pinMode(Relay_4, OUTPUT);
  digitalWrite(Relay_4, HIGH); 
  pinMode(Relay_5, OUTPUT);
  digitalWrite(Relay_5, HIGH); 
  pinMode(Relay_6, OUTPUT);
  digitalWrite(Relay_6, HIGH); 
  pinMode(Relay_7, OUTPUT);
  digitalWrite(Relay_7, HIGH); 
  pinMode(Relay_8, OUTPUT);
  digitalWrite(Relay_8, HIGH); 
  pinMode(Relay_9, OUTPUT);
  digitalWrite(Relay_9, HIGH); 
  
  

  setup_wifi();
  espClient.setInsecure();
  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);
}
void loop() {
    if (!client.connected()) {
    reconnect();
  }
  client.loop();

}
void setup_wifi() {
  delay(10);
  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  randomSeed(micros());
  Serial.println("");
  Serial.println("WiFi connected");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());
}
//------------Connect to MQTT Broker-----------------------------
void reconnect() {
  while (!client.connected()) {
    Serial.print("Connecting to MQTT ...");
    String clientID =  "ESPClient-";
    clientID += String(random(0xffff),HEX);
    if (client.connect(clientID.c_str(), mqtt_username, mqtt_password)) {
      Serial.println("connected");
      client.subscribe("esp32/client");
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" try again in 5 seconds");
      delay(5000);
    }
  }
}
//-----Call back Method for Receiving MQTT massage---------
void callback(char* topic, byte* payload, unsigned int length) {
    String message  = "";
    for(int i=0; i<length;i++) 
    {
      message += (char)payload[i];
    }  

    Serial.println("Received message [" + String(topic) + "]: " + message);
    Relay_Callback(message);
  
}
//-----Method for Publishing MQTT Messages---------
void publishMessage(const char* topic, String payload, boolean retained){
  if(client.publish(topic,payload.c_str(),true))
    Serial.println("Message published ["+String(topic)+"]: "+payload);
  ("Message published ["+String(topic)+"]: "+payload);
}


//-----Xu ly relay----------------------
void Relay_Callback(String message){
   message.trim(); // loại bỏ ký tự trắng

  if (message == "R1ON"){
     digitalWrite(Relay_1, LOW);
     Serial.println("1 ON");
  }
  else if (message == "R1OFF") digitalWrite(Relay_1, HIGH);

  else if (message == "R2ON") digitalWrite(Relay_2, LOW);
  else if (message == "R2OFF") digitalWrite(Relay_2, HIGH);

  else if (message == "R3ON") digitalWrite(Relay_3, LOW);
  else if (message == "R3OFF") digitalWrite(Relay_3, HIGH);

  else if (message == "R4ON") digitalWrite(Relay_4, LOW);
  else if (message == "R4OFF") digitalWrite(Relay_4, HIGH);

  else if (message == "R5ON") digitalWrite(Relay_5, LOW);
  else if (message == "R5OFF") digitalWrite(Relay_5, HIGH);

  else if (message == "R6ON") digitalWrite(Relay_6, LOW);
  else if (message == "R6OFF") digitalWrite(Relay_6, HIGH);

  else if (message == "R7ON") digitalWrite(Relay_7, LOW);
  else if (message == "R7OFF") digitalWrite(Relay_7, HIGH);

  else if (message == "R8ON") digitalWrite(Relay_8, LOW);
  else if (message == "R8OFF") digitalWrite(Relay_8, HIGH);

  else if (message == "R9ON"){
    digitalWrite(Relay_9, LOW);
    Serial.println("9 ON");
  } 
  else if (message == "R9OFF")
   {
    digitalWrite(Relay_9, HIGH);
    Serial.println("9 ON");
  }

  else Serial.println("Unknown command: " + message);





}