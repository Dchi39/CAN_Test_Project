
#include <Arduino.h>
#include <ADS1115_WE.h>
#include <Wire.h>
#include <ArduinoJson.h>
#include <Adafruit_MCP4725.h>
#include <Adafruit_MCP23X17.h>
#include <CanJsonComm.h>
#include "CallBacks.h"
#include "IOCallBacks.h"

// CAN Bus Pins
#define CANTX 1
#define CANRX 2

// I2C Addresses
#define I2C_ADDRESS 0x48
#define DAC_ADDR 0x63
#define MCP_ADDR 0x21

// Global Objects
Adafruit_MCP23X17 mcp;
TwoWire ioexpanderTwo(0);
#define resetpin 5

// MCP Outputs
#define Output1 0
#define Output2 1
#define Output3 2
#define Output4 3
#define Output5 4
#define Output6 5
#define Output7 6
#define Output8 7
#define Output9 8

String mode = "";
String mode2 = "";

//CanJsonComm IOExtender(0x100, 0x300, (gpio_num_t)CANTX, (gpio_num_t)CANRX);
CanJsonComm canNode(0x100, 0x200, (gpio_num_t)CANTX, (gpio_num_t)CANRX);

// JSON Document
JsonDocument prevdoc;

// Function Prototype
void SendCANdata(JsonDocument& doc);

// CAN Send Function
void SendCANdata(JsonDocument& doc) {
    if (prevdoc != doc) {
        canNode.sendJson(doc);
        prevdoc = doc;
    }
}

void light_on(){
    for(int i=0; i<8; i++) {
        mcp.digitalWrite(i+1, HIGH);
        delay(500);
    }
}

void setup() {
    Serial.begin(115200);
    delay(1000);
    Serial.println("Starting...");

    // Reset MCP
    pinMode(resetpin, OUTPUT);
    digitalWrite(resetpin, LOW);
    delay(10);
    digitalWrite(resetpin, HIGH);
    delay(100);

    // I2C Init
    Serial.println("Init I2C...");
    ioexpanderTwo.begin(8, 9);
    delay(100);

    // MCP Init
    Serial.print("MCP init at 0x21...");
    if (!mcp.begin_I2C(0x21, &ioexpanderTwo)) {
        Serial.println("FAILED!");
        while (1) delay(1000);
    }
    Serial.println("OK");

    // CAN Init
    Serial.println("Init CAN...");
    canNode.begin();
    //IOExtender.begin();
    canNode.onJsonReceived(handleJsonReceived);
    //IOExtender.onJsonReceived(handleIOJsonReceived);

    // MCP Outputs
    mcp.pinMode(Output1, OUTPUT);
    mcp.pinMode(Output2, OUTPUT);
    mcp.pinMode(Output3, OUTPUT);
    mcp.pinMode(Output4, OUTPUT);
    mcp.pinMode(Output5, OUTPUT);
    mcp.pinMode(Output6, OUTPUT);
    mcp.pinMode(Output7, OUTPUT);
    mcp.pinMode(Output8, OUTPUT);
    mcp.pinMode(Output9, OUTPUT);

    Serial.println("Ready!");
    Serial.println("Type START or STOP in Serial Monitor");
}

void loop() {
    canNode.loop();
    //IOExtender.loop();

    if (Serial.available()) {
        String command = Serial.readStringUntil('\n');
        command.trim();
        command.toUpperCase();

        if (command == "START") {
            Serial.println("START Command Received");

            // JsonDocument doc;
            // doc["Command"] = "START";
            // SendCANdata(doc);

            light_on();
        }

        else if (command == "STOP") {
            Serial.println("STOP Command Received");

            // JsonDocument doc;
            // doc["Command"] = "STOP";
            // SendCANdata(doc);

            mcp.digitalWrite(Output1, LOW);
            mcp.digitalWrite(Output2, LOW);
            mcp.digitalWrite(Output3, LOW);
            mcp.digitalWrite(Output4, LOW);
            mcp.digitalWrite(Output5, LOW);
            mcp.digitalWrite(Output6, LOW);
            mcp.digitalWrite(Output7, LOW);
            mcp.digitalWrite(Output8, LOW);
            mcp.digitalWrite(Output9, LOW);
        }

        else {
            Serial.println("Unknown Command");
        }
    }
}
