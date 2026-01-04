#include "CallBacks.h"
#include <Arduino.h>

// Define the variables here (only once)


void handleJsonReceived(const JsonDocument& doc) {
    Serial.println("JSON Received:");
    serializeJsonPretty(doc, Serial);

  
}