#ifndef CALLBACKS_H
#define CALLBACKS_H

#include <ArduinoJson.h>

extern String mode2;
extern String mode;

// Function declarations
void handleJsonReceived(const JsonDocument& doc);

#endif