#include "sdkconfig.h"
#include <Arduino.h>
#include <Bluepad32.h>
#include <inputManager.h>
#include <movement.h>

    void movement::Move()
    {
        Serial.printf("Stick X: %0f | Stick Y: %0f\n", InputManager::stickX, InputManager::stickY);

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
    }
