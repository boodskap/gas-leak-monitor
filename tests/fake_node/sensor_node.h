// Stands in for the shared sensor_node.h: settings, a battery, one file, and no radio.
#pragma once
#include "Arduino.h"
#include "config.h"
#include "sensor_link.h"

void prepareSensor();
void measure(sensorlink::Report& report, float chipC);
bool reportNow();
void reported(bool delivered);

extern uint16_t fakeBatteryMv;
inline uint16_t readBatteryMv() { return fakeBatteryMv; }
extern int32_t fakeLevel;  // the alarm level that somebody has set
inline int32_t setting(uint8_t code) { return code == sensorlink::kHighGasPercent ? fakeLevel : 0; }
extern float fakeFile;     // 0: not there
inline bool readFile(const char*, void* data, size_t size) { memcpy(data, &fakeFile, size); return fakeFile > 0; }
inline bool writeFile(const char*, const void* data, size_t size) { memcpy(&fakeFile, data, size); return true; }
inline void beginNode() { prepareSensor(); }
inline void runNode() {}
