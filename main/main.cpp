#include "sdkconfig.h"

#include <Arduino.h>
#include <Bluepad32.h>

ControllerPtr myControllers[1];

// Runs when a new Bluetooth controller connects
void onConnectedController(ControllerPtr ctl) {
    for (int i = 0; i < 1; i++) {
        if (myControllers[i] == nullptr) {
            Serial.printf("CALLBACK: Controller connected, index=%d, model=%s\n",
                          i, ctl->getModelName().c_str());
            ControllerProperties properties = ctl->getProperties();
            Serial.printf("VID=0x%04x, PID=0x%04x, BTAddr=%02x:%02x:%02x:%02x:%02x:%02x\n",
                          properties.vendor_id, properties.product_id,
                          properties.btaddr[0], properties.btaddr[1], properties.btaddr[2],
                          properties.btaddr[3], properties.btaddr[4], properties.btaddr[5]);
            myControllers[i] = ctl;
            // Set player indicator LED to match slot index (1-based bitmask)
            ctl->setPlayerLEDs(1 << i);
            return;
        }
    }
    Serial.println("CALLBACK: Controller connected, but no empty slot available");
}

// Runs when a controller disconnects
void onDisconnectedController(ControllerPtr ctl) {
    for (int i = 0; i < 1; i++) {
        if (myControllers[i] == ctl) {
            Serial.printf("CALLBACK: Controller disconnected from index=%d\n", i);
            myControllers[i] = nullptr;
            return;
        }
    }
}

void processGamepad(ControllerPtr ctl) {
    // Analog sticks: normalized to [-511, 512]
    // Pedals (L2/brake, R2/throttle): normalized to [0, 1023]
    Serial.printf(
        "idx=%d, dpad=0x%02x, buttons=0x%04x, misc=0x%02x, "
        "LX=%4d, LY=%4d, RX=%4d, RY=%4d, brake=%4d, throttle=%4d\n",
        ctl->index(), ctl->dpad(), ctl->buttons(), ctl->miscButtons(),
        ctl->axisX(), ctl->axisY(), ctl->axisRX(), ctl->axisRY(),
        ctl->brake(), ctl->throttle());


        //TESTING INPUT!!!
    // Play a 250 ms rumble burst when the user presses Cross / A
    if (ctl->a()) {
        ctl->playDualRumble(0 /* delayedStartMs */, 250 /* durationMs */,
                            0x80 /* weakMagnitude */, 0x40 /* strongMagnitude */);
    }

    // Cycle the RGB lightbar when the user presses Square / X
    if (ctl->x()) {
        static uint8_t r = 255, g = 0, b = 128;
        ctl->setColorLED(r, g, b);
        r += 32;
        g += 64;
        b += 16;
    }
}

void setup() {
    Serial.begin(115200);
    Serial.printf("Bluepad32 Firmware: %s\n", BP32.firmwareVersion());

    // Initialize Bluepad32 and register connection lifecycle callbacks
    BP32.setup(&onConnectedController, &onDisconnectedController);

    // Optional: Enable virtual devices so DS4/DualSense touchpads appear as a separate Mouse
    BP32.enableVirtualDevice(false);
}

void loop() {
    // Poll Bluepad32; returns true if at least one controller updated
    bool dataUpdated = BP32.update();
    if (dataUpdated) {
        for (int i = 0; i < 1; i++) {
            ControllerPtr ctl = myControllers[i];
            if (ctl && ctl->isConnected() && ctl->hasData()) {
                if (ctl->isGamepad()) {
                    processGamepad(ctl);
                }
            }
        }
    }
    delay(15);
}