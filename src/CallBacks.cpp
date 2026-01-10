#include "CallBacks.h"
#include <Arduino.h>

// Define the variables here (only once)

void handleJsonReceived(const JsonDocument& doc) {
    Serial.println("JSON Received:");
    serializeJsonPretty(doc, Serial);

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
  
}