#ifndef main_cpp
#define main_cpp

#include <Arduino.h>
#include "SerialCommandsHandler/SerialCommandsHandler.h"
#include "SettingsHandler/SettingsHandler.h"
#include "OTAHandler.h"
#include "Platform/Platform.h"
#include "WebServer.h"
#include "Logger/Logger.h"

volatile int platformMotorPowerPin = D1;

//  Cut off power to the platform motor when at least one sensor changes its state to prevent the platform from breaking
void IRAM_ATTR cutOffMotorPower()
{
  digitalWrite(platformMotorPowerPin, false);
}

void setup()
{
  delay(1000);
  Serial.begin(74880);
  delay(1000);
  Logger::instance().addOutput(Serial);

  FiloLogBuffer memoryLogs(20);
  Logger::instance().addOutput(memoryLogs);

  LOG(LogLevel::INFO) << "Booting";

  SettingsHandler settings = SettingsHandler();

  int sensor1Pin = D2;
  int sensor2Pin = D5;
  attachInterrupt(digitalPinToInterrupt(sensor1Pin), cutOffMotorPower, CHANGE);
  attachInterrupt(digitalPinToInterrupt(sensor2Pin), cutOffMotorPower, CHANGE);
  Platform platform = Platform(platformMotorPowerPin, D0, sensor1Pin, sensor2Pin);

  SerialCommandsHandler serialCommandsHandler = SerialCommandsHandler(&settings, &platform);

  OTAHandler _OTAHandler = OTAHandler(settings.getWiFiNetworkName(), settings.getWiFiNetworkPassword());

  WebServer webServer = WebServer(&platform, &memoryLogs);

  // Main loop.
  while (true)
  {
    ESP.wdtFeed();
    _OTAHandler.update();
    platform.update();
    serialCommandsHandler.update();
    webServer.update();
  }
}

void loop() {}

#endif