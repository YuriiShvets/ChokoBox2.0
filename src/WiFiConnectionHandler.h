#ifndef WiFiConnectionHandler_h
#define WiFiConnectionHandler_h
#pragma once

#include "Logger/Logger.h"

#include <ESP8266WiFi.h>
#include <WiFiClient.h>

using namespace std;

//	Logger must be initialized externaly

class WiFiConnectionHandler
{
private:
    String ssid;
    String password;
    bool isWiFiConnected = false;

public:
    WiFiConnectionHandler(String ssid, String password) : ssid(ssid), password(password)
    {
        WiFi.mode(WIFI_STA);
        WiFi.begin(ssid.c_str(), password.c_str());
        update();
    }

    void update()
    {
        if (WiFi.waitForConnectResult() != WL_CONNECTED)
        {
            isWiFiConnected = false;
            LOG(LogLevel::WARN) << "WiFi connection failed, retrying...";
            WiFi.begin(ssid.c_str(), password.c_str());
        }
        else if (!isWiFiConnected)
        {
            isWiFiConnected = true;
            LOG(LogLevel::INFO) << "WiFi connected";
            LOG(LogLevel::INFO) << "IP address: " << WiFi.localIP();
        }
    }
};

#endif