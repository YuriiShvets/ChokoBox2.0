#ifndef main_cpp
#define main_cpp

#include <Arduino.h>
#include "SerialCommandsHandler/SerialCommandsHandler.h"
#include "SettingsHandler/SettingsHandler.h"
#include "OTAHandler.h"
#include "Platform.h"
#include "WebServer.h"
#include "Logger/Logger.h"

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

  Platform platform = Platform(D1, D0, D2, D5);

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