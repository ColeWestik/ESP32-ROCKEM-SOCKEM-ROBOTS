file(GLOB servo_srcs "../.pio/libdeps/esp32dev/ESP32Servo/src/*.cpp")

set(srcs
        "main.c"
        "main.cpp"
        "InputManager.cpp"
        "movement.cpp")

set(requires "bluepad32" "bluepad32_arduino" "arduino" "btstack")

idf_component_register(SRCS "${srcs}"
                    INCLUDE_DIRS "." "../.pio/libdeps/esp32dev/ESP32Servo/src"
                    REQUIRES "${requires}")
