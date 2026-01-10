#include "CallBacks.h"
#include <Arduino.h>

// Define the variables here (only once)

<<<<<<< HEAD
=======

>>>>>>> c09a2988e22d431485dac38bcba24c4c03d76520
void handleJsonReceived(const JsonDocument& doc) {
    Serial.println("JSON Received:");
    serializeJsonPretty(doc, Serial);

<<<<<<< HEAD
    if (doc.containsKey("command")) {
        extern String mode;
        mode = doc["command"].as<String>();
        Serial.print("Command changed to: ");
        Serial.println(mode);
        serializeJsonPretty(doc, Serial);
    }
     if (doc.containsKey("msg"))
    {
        extern String mode2;
        mode2 = doc["msg"].as<String>();
        serializeJsonPretty(doc, Serial);
        Serial.println();
        Serial.print("📩 CAN RX: ");
        Serial.println(doc["msg"].as<const char*>());
    }
=======
>>>>>>> c09a2988e22d431485dac38bcba24c4c03d76520
  
}