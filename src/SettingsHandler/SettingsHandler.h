#ifndef SettingsHandler_h
#define SettingsHandler_h
#pragma once

#include "UnsignedInt8Setting.h"
#include "StringSetting.h"
#include "Logger/Logger.h"

#include <EEPROM.h>
#include <stdexcept>

//	Logger must be initialized externaly.

class SettingsHandler
{

private:
    StringSetting *WiFiNettworkName = NULL;
    StringSetting *WiFiNettworkPassword = NULL;
    StringSetting *ntpServer1 = NULL;
    StringSetting *ntpServer2 = NULL;
    StringSetting *ntpServer3 = NULL;
    StringSetting *PosixTimeZone = NULL;

public:
    SettingsHandler()
    {
        WiFiNettworkName = new StringSetting(0, maxWiFiNetworkNameLength);
        WiFiNettworkPassword = new StringSetting(WiFiNettworkName->getAddress() + WiFiNettworkName->getMaxSize(), maxWiFiNetworkPasswordLength);

        ntpServer1 = new StringSetting(WiFiNettworkPassword->getAddress() + WiFiNettworkPassword->getMaxSize(), maxNtpServerLength);
        ntpServer2 = new StringSetting(ntpServer1->getAddress() + ntpServer1->getMaxSize(), maxNtpServerLength);
        ntpServer3 = new StringSetting(ntpServer2->getAddress() + ntpServer2->getMaxSize(), maxNtpServerLength);

        PosixTimeZone = new StringSetting(ntpServer3->getAddress() + ntpServer3->getMaxSize(), maxPOSIXTimeZoneLength);

        uint16_t usedMemory = WiFiNettworkName->getMaxSize() + WiFiNettworkPassword->getMaxSize() + ntpServer1->getMaxSize() + ntpServer2->getMaxSize() + ntpServer3->getMaxSize() + PosixTimeZone->getMaxSize();
        LOG(LogLevel::INFO) << "used EEPROM memory: " << usedMemory << " bytes.";
        EEPROM.begin(usedMemory);

        WiFiNettworkName->updateFromMemory();
        WiFiNettworkPassword->updateFromMemory();
        ntpServer1->updateFromMemory();
        ntpServer2->updateFromMemory();
        ntpServer3->updateFromMemory();
        PosixTimeZone->updateFromMemory();
    }

    //  -------------------- Wi-Fi network name setting --------------------

    const uint8_t minWiFiNetworkNameLength = 2;
    const uint8_t maxWiFiNetworkNameLength = 32;
    const string WiFiNetworkNameForbiddenCharacters = "?\"$[\\]+";
    const string WiFiNetworkNameForbiddenStartCharacters = "!#;";

    void setWiFiNetworkName(String newWiFiNetworkName)
    {
        if (newWiFiNetworkName.length() < minWiFiNetworkNameLength)
        {
            throw runtime_error(string("The Wi-Fi network name cannot contain less than ") + to_string(minWiFiNetworkNameLength) + " characters.");
        }
        if (newWiFiNetworkName.length() > maxWiFiNetworkNameLength)
        {
            throw runtime_error(string("The Wi-Fi network name cannot contain more than ") + to_string(maxWiFiNetworkNameLength) + " characters.");
        }

        for (char forbiddenCharacter : WiFiNetworkNameForbiddenCharacters)
        {
            if (newWiFiNetworkName.indexOf(forbiddenCharacter) != -1)
            {
                throw runtime_error(WiFiNetworkNameForbiddenCharacters + " characters are forbidden for use in Wi-Fi network name.");
            }
        }

        for (char forbiddenStartCharacter : WiFiNetworkNameForbiddenStartCharacters)
        {
            if (newWiFiNetworkName.indexOf(forbiddenStartCharacter) == 0)
            {
                throw runtime_error(WiFiNetworkNameForbiddenStartCharacters + " characters are forbidden for use at start of the Wi-Fi network name.");
            }
        }

        WiFiNettworkName->setValue(newWiFiNetworkName);
    }

    String getWiFiNetworkName()
    {
        return WiFiNettworkName->getValue();
    }

    //  -------------------- Wi-Fi network password setting --------------------

    const uint8_t minWiFiNetworkPasswordLength = 8;
    const uint8_t maxWiFiNetworkPasswordLength = 63;

    void setWiFiNetworkPassword(String newWiFiNetworkPassword)
    {
        if (newWiFiNetworkPassword.length() < minWiFiNetworkPasswordLength)
        {
            throw runtime_error(string("The Wi-Fi network password cannot contain less than ") + to_string(minWiFiNetworkPasswordLength) + " characters.");
        }
        if (newWiFiNetworkPassword.length() > maxWiFiNetworkPasswordLength)
        {
            throw runtime_error(string("The Wi-Fi network password cannot contain more than ") + to_string(maxWiFiNetworkPasswordLength) + " characters.");
        }

        WiFiNettworkPassword->setValue(newWiFiNetworkPassword);
    }

    String getWiFiNetworkPassword()
    {
        return WiFiNettworkPassword->getValue();
    }

    //  -------------------- NTP servers settings --------------------

    const uint8_t maxNtpServerLength = 19;

    void setNtpServer1(String newNtpServer1)
    {
        if (newNtpServer1.length() > maxNtpServerLength)
        {
            throw runtime_error(string("The NTP server address cannot contain more than ") + to_string(maxNtpServerLength) + " characters.");
        }

        ntpServer1->setValue(newNtpServer1);
    }

    void setNtpServer2(String newNtpServer2)
    {
        if (newNtpServer2.length() > maxNtpServerLength)
        {
            throw runtime_error(string("The NTP server address cannot contain more than ") + to_string(maxNtpServerLength) + " characters.");
        }

        ntpServer2->setValue(newNtpServer2);
    }

    void setNtpServer3(String newNtpServer3)
    {
        if (newNtpServer3.length() > maxNtpServerLength)
        {
            throw runtime_error(string("The NTP server address cannot contain more than ") + to_string(maxNtpServerLength) + " characters.");
        }

        ntpServer3->setValue(newNtpServer3);
    }

    String getNtpServer1()
    {
        return ntpServer1->getValue();
    }

    String getNtpServer2()
    {
        return ntpServer2->getValue();
    }

    String getNtpServer3()
    {
        return ntpServer3->getValue();
    }

    //  -------------------- POSIX time zone setting --------------------

    const uint8_t maxPOSIXTimeZoneLength = 28;

    void setPosixTimeZone(String newPOSIXTimeZone)
    {
        if (newPOSIXTimeZone.length() > maxPOSIXTimeZoneLength)
        {
            throw runtime_error(string("The POSIX Time zone cannot contain more than ") + to_string(maxPOSIXTimeZoneLength) + " characters.");
        }

        PosixTimeZone->setValue(newPOSIXTimeZone);
    }

    String getPosixTimeZone()
    {
        return PosixTimeZone->getValue();
    }

    // -------------------------------------------------------------------------

    ~SettingsHandler() {}
};

#endif
