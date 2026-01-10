#ifndef IOCALLBACKS_H
#define IOCALLBACKS_H

#include <ArduinoJson.h>

extern bool debug;

void handleIOJsonReceived(const JsonDocument& doc);

#endif