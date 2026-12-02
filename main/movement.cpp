#include "sdkconfig.h"
#include <Arduino.h>
#include <Bluepad32.h>
#include <inputManager.h>
#include <movement.h>
#include <ESP32Servo.h>

    static Servo panServo;
    static Servo tiltServo;

    void movement::Init() 
    {
        panServo.attach(13, 500, 2500);
        tiltServo.attach(14, 500, 2500);
    }

    float mapStickToAngle(float stickVal) 
    {
        // Normalize (-512..511) to (-1.0..1.0)
        float normalized = stickVal / 512.0f;
    
        // Convert (-1.0..1.0) to (0.0..180.0), with 0.0 -> 90.0
        float angle = (normalized + 1.0f) * 90.0f;
    
        // Clamp strictly between 0 and 180 so servos never overdrive
        if (angle < 0.0f) angle = 0.0f;
        if (angle > 180.0f) angle = 180.0f;
    
        return angle;
    }

    void RotateServos(float pan, float tilt) 
    {
        panServo.write((int)pan);
        tiltServo.write((int)tilt);
    }

    void movement::Move()
    {
        if (InputManager::buttonA) 
        {
            InputManager::PlayRumble(0, 100, 0x80, 0x40);
        }

         if (InputManager::buttonX) 
        {
            InputManager::PlayRumble(0, 100, 0x80, 0x40);
        }

         if (InputManager::buttonY) 
        {
            InputManager::PlayRumble(0, 100, 0x80, 0x40);
        }

         if (InputManager::buttonB) 
        {
            InputManager::PlayRumble(0, 100, 0x80, 0x40);
        }

        float panAngle = mapStickToAngle(InputManager::stickX);
        float tiltAngle = mapStickToAngle(InputManager::stickY);

        Serial.printf("Stick X: %0f | Stick Y: %0f\n", panAngle, tiltAngle);
        RotateServos(panAngle, tiltAngle);
    }


   



 