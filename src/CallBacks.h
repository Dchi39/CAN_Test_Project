#ifndef CALLBACKS_H
#define CALLBACKS_H

#include <ArduinoJson.h>

extern String command_status;

// Function declarations
void handleJsonReceived(const JsonDocument& doc);

#endif