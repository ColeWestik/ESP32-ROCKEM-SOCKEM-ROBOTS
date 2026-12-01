#include "sdkconfig.h"
#include <Arduino.h>
#include <Bluepad32.h>
#include <inputManager.h>
#include <movement.h>

float InputManager::stickX = 0.0f;
float InputManager::stickY = 0.0f;
bool InputManager::buttonA = false;
bool InputManager::buttonX = false;
bool InputManager::buttonY = false;
bool InputManager::buttonB = false;
ControllerPtr InputManager::activeCtl = nullptr;

int deadzone = 30;

void InputManager::ProcessGamepad(ControllerPtr ctl) 
{   
    activeCtl = ctl;

    stickX = (ctl->axisX());
    stickY = (ctl->axisY()) * (-1);

    if (fabsf(stickX) < deadzone) 
    {
        stickX = 0;
    }
    if (fabsf(stickY) < deadzone)
    {
        stickY = 0;
    }

    buttonA = ctl->a();
    buttonB = ctl->b();
    buttonX = ctl->x();
    buttonY = ctl->y();  
    
    movement::Move();
}

void InputManager::PlayRumble(uint16_t delayedStartMs, uint16_t durationMs, uint8_t weakMagnitude, uint8_t strongMagnitude) 
{
    activeCtl->playDualRumble(delayedStartMs, durationMs, weakMagnitude, strongMagnitude);
}

