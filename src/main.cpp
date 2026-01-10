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
#define I2C_ADDRESS 0x48  // ADS1115
#define DAC_ADDR 0x63     // MCP4725
#define MCP_ADDR 0x21     // MCP23X17

// Global Objects
Adafruit_MCP23X17 mcp;
TwoWire ioexpanderTwo(0);
#define resetpin 5

#define in1 19
#define in2 20

#define Output1 0 // MCP23XXX pin LED is attached to
#define Output2 1
#define Output3 2
#define Output4 3
#define Output5 4
#define Output7 6
#define Output8 7
#define Output9 8

CanJsonComm IOExtender(0x100, 0x300, (gpio_num_t)CANTX, (gpio_num_t)CANRX);
CanJsonComm canNode(0x100, 0x200, (gpio_num_t)CANTX, (gpio_num_t)CANRX);

// JSON Document
JsonDocument prevdoc;

void IRAM_ATTR Start_btn();
void IRAM_ATTR Stop_btn();

volatile bool start_btn_FLAG = false;
volatile bool stop_btn_FLAG = false;

// Function Prototypes
void SendCANdata(JsonDocument& doc);

// CAN Communication
void SendCANdata(JsonDocument& doc) {
    if (prevdoc != doc) {
        canNode.sendJson(doc);
        prevdoc = doc;
    }
}

void IRAM_ATTR Start_btn(){
    //unsigned long now = millis();
    start_btn_FLAG = true;
}

void IRAM_ATTR Stop_btn(){
    stop_btn_FLAG = true;
}

void setup() {
    Serial.begin(115200);
    delay(1000);
    Serial.println("Starting...");
    
    // Initialize reset pin FIRST
    pinMode(resetpin, OUTPUT);
    digitalWrite(resetpin, LOW);
    delay(10);
    digitalWrite(resetpin, HIGH);
    delay(100);

    
    // Initialize I2C - try without setting clock first
    Serial.println("Init I2C...");
    ioexpanderTwo.begin(8, 9);
    delay(100);
    
    Serial.println("Testing I2C...");
    // Test if I2C is working at all
    ioexpanderTwo.beginTransmission(0x21);
    byte error = ioexpanderTwo.endTransmission();
    Serial.print("Test result: ");
    Serial.println(error); // 0=success, other=error

    // Initialize MCP23X17
    Serial.print("MCP init at 0x21...");
    if (!mcp.begin_I2C(0x21, &ioexpanderTwo)) {
        Serial.println("FAILED!");
        Serial.println("ERROR: Check if MCP is powered and wired correctly");
        Serial.println("Halting...");
        while (1) delay(1000);
    }
    Serial.println("OK");
    
    // NOW initialize CAN after MCP works
    Serial.println("Init CAN...");
    canNode.begin();
    IOExtender.begin();
 
    canNode.onJsonReceived(handleJsonReceived);
    IOExtender.onJsonReceived(handleIOJsonReceived);

    // configure pin for output
    mcp.pinMode(Output1, OUTPUT);
    mcp.pinMode(Output2, OUTPUT);
    mcp.pinMode(Output3, OUTPUT);
    mcp.pinMode(Output4, OUTPUT);
    mcp.pinMode(Output9, OUTPUT);

    attachInterrupt(digitalPinToInterrupt(in1), Start_btn, RISING);
    attachInterrupt(digitalPinToInterrupt(in2), Stop_btn, RISING);
    
    Serial.println("Ready!");
}

void loop() {
    canNode.loop();
    IOExtender.loop();
    
    if (start_btn_FLAG)
    {
        Serial.println("Start Button Pressed");
        start_btn_FLAG = false;

        JsonDocument doc;
        doc["Command"] = "START";
        SendCANdata(doc);

        mcp.digitalWrite(Output1, HIGH);
        mcp.digitalWrite(Output2, HIGH);
        mcp.digitalWrite(Output3, HIGH);
        mcp.digitalWrite(Output4, HIGH);
        mcp.digitalWrite(Output9, HIGH);
        delay(500);

    }
    if (stop_btn_FLAG)
    {
        Serial.println("Stop Button Pressed");
        stop_btn_FLAG = false;

        JsonDocument doc;
        doc["Command"] = "STOP";
        SendCANdata(doc);

        mcp.digitalWrite(Output1, LOW);
        mcp.digitalWrite(Output2, LOW);
        mcp.digitalWrite(Output3, LOW);
        mcp.digitalWrite(Output4, LOW);
        mcp.digitalWrite(Output9, LOW);
        delay(200);
    }
}

