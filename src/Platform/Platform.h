#ifndef Platform_h
#define Platform_h
#pragma once

#include "Logger/Logger.h"
#include "PlatformState.h"

#include <Arduino.h>
#include <Servo.h>
#include <Bounce2.h>
#include <stdexcept>

using namespace std;

//	Logger must be initialized externaly.

class Platform
{

private:
    int powerPin;

    Servo servo; // A slightly modified servo is used as a motor to move the platform.
    int servoOpeningPosition = 0;
    int servoSTOWPosition = 98;
    int servoClosingPosition = 180;

    Bounce2::Button limitSwitch1;
    Bounce2::Button limitSwitch2;

    long unsigned int maxPlatformMovementDuration = 20000; //  in milliseconds.

    PlatformState state;

    String PlatformStateToString(PlatformState platformState)
    {
        switch (platformState)
        {
        case PlatformState::CLOSED:
            return "CLOSED";
        case PlatformState::OPEN:
            return "OPEN";
        case PlatformState::MOVING:
            return "MOVING";
            ;
        }
        return "UNKNOWN";
    }

    void updateState()
    {
        PlatformState previousState = state;

        limitSwitch1.update();
        limitSwitch2.update();
        if (!limitSwitch1.read() && !limitSwitch2.read())
        {
            state = PlatformState::CLOSED;
        }
        else if (limitSwitch1.read() && limitSwitch2.read())
        {
            state = PlatformState::OPEN;
        }
        else
        {
            state = PlatformState::MOVING;
        }

        if (previousState != state)
        {
            LOG(LogLevel::INFO) << "Platform state changed from " << PlatformStateToString(previousState) << " to " << PlatformStateToString(state);
        }
    }

public:
    Platform(int powerPin, int servoPin, int sensor1Pin, int sensor2Pin)
    {
        this->powerPin = powerPin;
        pinMode(powerPin, OUTPUT);
        digitalWrite(powerPin, false);

        servo.attach(servoPin);
        servo.write(servoSTOWPosition);

        long unsigned int debounceInterval = 100; // milliseconds.

        limitSwitch1 = Bounce2::Button();
        limitSwitch1.attach(sensor1Pin, INPUT_PULLUP);
        limitSwitch1.interval(debounceInterval);
        limitSwitch1.update();

        limitSwitch2 = Bounce2::Button();
        limitSwitch2.attach(sensor2Pin, INPUT_PULLUP);
        limitSwitch2.interval(debounceInterval);
        limitSwitch2.update();

        updateState();

        if (state != PlatformState::CLOSED)
        {
            try
            {
                close();
            }
            catch (runtime_error &e)
            {
                LOG(LogLevel::ERROR) << e.what();
            }
        }
    }

    void update()
    {
        updateState();
    }

    void open()
    {
        long unsigned int startTime = millis();
        updateState();
        while (state != PlatformState::OPEN)
        {
            ESP.wdtFeed();

            digitalWrite(powerPin, true);
            servo.write(servoOpeningPosition);

            updateState();
            if (millis() - startTime > maxPlatformMovementDuration)
            {
                servo.write(servoSTOWPosition);
                digitalWrite(powerPin, false);
                throw runtime_error("Can't open the platform.");
            }
        }
        servo.write(servoSTOWPosition);
        digitalWrite(powerPin, false);
    }

    void close()
    {
        long unsigned int startTime = millis();
        updateState();
        while (state != PlatformState::CLOSED)
        {
            ESP.wdtFeed();

            digitalWrite(powerPin, true);
            servo.write(servoClosingPosition);

            updateState();
            if (millis() - startTime > maxPlatformMovementDuration)
            {
                servo.write(servoSTOWPosition);
                digitalWrite(powerPin, false);
                throw runtime_error("Can't close the platform.");
            }
        }
        servo.write(servoSTOWPosition);
        digitalWrite(powerPin, false);
    }
};

#endif // Platform_h