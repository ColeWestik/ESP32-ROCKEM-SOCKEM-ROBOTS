#pragma once

class InputManager
{
    public:
      static void ProcessGamepad(ControllerPtr ctl);
      static float stickX;
      static float stickY;
      static bool buttonA;
      static bool buttonX;
      static bool buttonY;
      static bool buttonB;
      static void PlayRumble(uint16_t delayedStartMs, uint16_t durationMs, uint8_t weakMagnitude, uint8_t strongMagnitude);

    private:
      static ControllerPtr activeCtl;
};