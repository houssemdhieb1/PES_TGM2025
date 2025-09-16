#include "BluetoothSerial.h"
#include <ESP32Servo.h>  // ESP32-compatible library

Servo myServo;  
BluetoothSerial SerialBT;  

void setup() {
  Serial.begin(115200);          
  SerialBT.begin("ESP32_BT");    
  Serial.println("Bluetooth Started! Pair your phone.");
  myServo.attach(15);  // attach servo signal pin
}

void loop() {
  if (SerialBT.available()) {       
    String msg = SerialBT.readString();
    msg.trim();  // remove any trailing newline or spaces
    Serial.print("Received: "); 
    Serial.println(msg);            

    if (msg == "0") {
        myServo.write(90);   // move to 50 degrees
    }
    else if (msg == "1") {
        myServo.write(180);  // move to 180 degrees
    }
  }

  // Optional: send a reply back to the phone
  // SerialBT.println("Message received!");
}
