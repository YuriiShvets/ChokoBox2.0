#ifndef Platform_h
#define Platform_h
#pragma once

#include "Logger/Logger.h"
#include "PlatformState.h"

#include <Arduino.h>
#include <Servo.h>
#include <Bounce2.h>
#include <stdexcept>
#include <queue>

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
    queue<PlatformState> nextStates;
    long unsigned int movementStartTime = 0;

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

        close();
    }

    void update()
    {
        updateState();
        if (!nextStates.empty())
        {
            PlatformState nextState = nextStates.front();
            if (state == nextState)
            {
                nextStates.pop();
                digitalWrite(powerPin, false);
                servo.write(servoSTOWPosition);
                movementStartTime = millis();
            }
            else if (nextState == PlatformState::CLOSED)
            {
                digitalWrite(powerPin, true);
                servo.write(servoClosingPosition);
                if (millis() - movementStartTime > maxPlatformMovementDuration)
                {
                    servo.write(servoSTOWPosition);
                    digitalWrite(powerPin, false);
                    LOG(LogLevel::ERROR) << "Can't close the platform.";
                    while (!nextStates.empty())
                    {
                        nextStates.pop();
                    }
                }
            }
            else if (nextState == PlatformState::OPEN)
            {
                digitalWrite(powerPin, true);
                servo.write(servoOpeningPosition);
                if (millis() - movementStartTime > maxPlatformMovementDuration)
                {
                    servo.write(servoSTOWPosition);
                    digitalWrite(powerPin, false);
                    LOG(LogLevel::ERROR) << "Can't open the platform.";
                    while (!nextStates.empty())
                    {
                        nextStates.pop();
                    }
                }
            }
        }
    }

    void open()
    {
        if (nextStates.empty())
        {
            movementStartTime = millis();
        }
        nextStates.push(PlatformState::OPEN);
    }

    void close()
    {
        if (nextStates.empty())
        {
            movementStartTime = millis();
        }
        nextStates.push(PlatformState::CLOSED);
    }
};

#endif // Platform_h