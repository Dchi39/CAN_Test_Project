#ifndef CALLBACKS_H
#define CALLBACKS_H

#include <ArduinoJson.h>

<<<<<<< HEAD
extern String mode2;
extern String mode;
=======
extern String command_status;
>>>>>>> c09a2988e22d431485dac38bcba24c4c03d76520

// Function declarations
void handleJsonReceived(const JsonDocument& doc);

#endif