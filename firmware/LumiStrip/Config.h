#pragma once
// Copy Secrets.example.h to Secrets.h locally before compiling the sketch.
#include "Secrets.h"
static_assert(sizeof(AP_PASSWORD) >= 9 && sizeof(AP_PASSWORD) <= 64,
              "Set a private 8 to 63 character setup password in Secrets.h");
constexpr char AP_NAME[]="LumiStrip-Setup";
constexpr int DATA_PIN=4;
constexpr int PAIR_BUTTON=9; // BOOT. Press only after the board has finished booting.
constexpr char BLE_NAME[]="LumiStrip";
