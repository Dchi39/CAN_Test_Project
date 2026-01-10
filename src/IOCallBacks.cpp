#include "IOCallBacks.h"
#include <Arduino.h>


void handleIOJsonReceived(const JsonDocument& doc) {
    Serial.println("IO Extender JSON Received:");
    serializeJsonPretty(doc, Serial);
    
    // Handle any IO extender specific messages here
}