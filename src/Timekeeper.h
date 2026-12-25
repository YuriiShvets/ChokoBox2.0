#ifndef Timekeeper_h
#define Timekeeper_h
#pragma once

#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <time.h>

//  Wi-Fi must be handled externaly
//  Logger must be initialized externaly

class Timekeeper
{

private:
    String ntpServer1;
    String ntpServer2;
    String ntpServer3;
    String posixTimeZone;

public:
    Timekeeper(String ntpServer1, String ntpServer2, String ntpServer3, String posixTimeZone) : ntpServer1(ntpServer1), ntpServer2(ntpServer2), ntpServer3(ntpServer3), posixTimeZone(posixTimeZone)
    {
        configTime(this->posixTimeZone.c_str(), this->ntpServer1.c_str(), this->ntpServer2.c_str(), this->ntpServer3.c_str());
    }

    String getCurrentTime(const char *format)
    {
        time_t now = time(nullptr);

        struct tm *timeinfo = localtime(&now);

        char buffer[25];
        strftime(buffer, sizeof(buffer), format, timeinfo);

        return String(buffer);
    }

    bool isTimeSynchronized()
    {
        time_t now = time(nullptr);
        return now >= 1704067200; // 1704067200 is 2024-01-01 00:00:00 UTC
    }
};

#endif