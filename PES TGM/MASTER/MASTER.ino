#include <WiFi.h>
#include "BluetoothSerial.h"
#include <ESP32Servo.h>   // use ESP32-compatible library

Servo myServo;  
BluetoothSerial SerialBT;  

const char* ssid     = "IEEE";
const char* password = "12345678";

const char* host = "192.168.197.147";  
const uint16_t port = 3333;

String msg = "";

void setup() {
  Serial.begin(115200);
  SerialBT.begin("ESP32_BT");    
  myServo.attach(13);  // pick valid PWM pin for ESP32

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected!");
}

void loop() {
  if (SerialBT.available()) {       
    msg = SerialBT.readString();  
    msg.trim();
    Serial.print("Received via BT: "); 
    Serial.println(msg);            
  }

  if (msg.length() > 0) {   
    WiFiClient client;
    if (client.connect(host, port)) {
      client.println(msg);
      Serial.print("Sent via WiFi: ");
      Serial.println(msg);

      if (msg == "0") {
        myServo.write(0); 
        Serial.println("Servo moved to 0°");
      }
      else if (msg == "1") {
        myServo.write(90); 
        Serial.println("Servo moved to 90°");
      }
    } else {
      Serial.println("Connection to Slave failed.");
    }
    client.stop();  
    msg = "";       
  }

  delay(200);
}
