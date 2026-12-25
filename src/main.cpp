#ifndef main_cpp
#define main_cpp

#include <Arduino.h>
#include "SerialCommandsHandler/SerialCommandsHandler.h"
#include "SettingsHandler/SettingsHandler.h"
#include "OTAHandler.h"
#include "Platform/Platform.h"
#include "WebServer.h"
#include "Logger/Logger.h"
#include "Timekeeper.h"

using namespace std;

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

  SettingsHandler settings = SettingsHandler();

  WiFi.mode(WIFI_STA);
  WiFi.begin(settings.getWiFiNetworkName(), settings.getWiFiNetworkPassword());

  bool isTimeSynchronized = false;
  Timekeeper *timekeeper = new Timekeeper(settings.getNtpServer1(), settings.getNtpServer2(), settings.getNtpServer3(), settings.getPosixTimeZone());
  LogStream::setTimekeeper(timekeeper);

  LOG(LogLevel::INFO) << "Booting";

  int sensor1Pin = D2;
  int sensor2Pin = D5;
  attachInterrupt(digitalPinToInterrupt(sensor1Pin), cutOffMotorPower, CHANGE);
  attachInterrupt(digitalPinToInterrupt(sensor2Pin), cutOffMotorPower, CHANGE);
  Platform platform = Platform(platformMotorPowerPin, D0, sensor1Pin, sensor2Pin);

  SerialCommandsHandler serialCommandsHandler = SerialCommandsHandler(&settings, &platform);

  OTAHandler _OTAHandler = OTAHandler();

  WebServer webServer = WebServer(&platform, &memoryLogs);

  bool isWiFiConnected = false;

  // Main loop.
  while (true)
  {
    ESP.wdtFeed();

    // WiFi connection handling.
    if (WiFi.waitForConnectResult() != WL_CONNECTED)
    {
      isWiFiConnected = false;
      LOG(LogLevel::WARN) << "WiFi connection failed, retrying...";
      WiFi.begin(settings.getWiFiNetworkName(), settings.getWiFiNetworkPassword());
    }
    else if (!isWiFiConnected)
    {
      isWiFiConnected = true;
      LOG(LogLevel::INFO) << "WiFi connected";
      LOG(LogLevel::INFO) << "IP address: " << WiFi.localIP();
    }

    //  Real-time clock synchronization handling.
    if (!isTimeSynchronized && timekeeper->isTimeSynchronized())
    {
      LOG(LogLevel::INFO) << "Time is synchronized.";
      isTimeSynchronized = true;
    }

    _OTAHandler.update();
    platform.update();
    serialCommandsHandler.update();
    webServer.update();
  }
}

void loop() {}

#endif