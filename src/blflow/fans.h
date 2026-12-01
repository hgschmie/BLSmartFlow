#ifndef _FAN
#define _FAN

#include "types.h"
#include "post-print.h"
#include "filter-lifetime.h"

const int FanPower1 = 17;
const int FanPower2 = 16;

void fansetup() {
    pinMode(FanPower1, OUTPUT);
    pinMode(FanPower2, OUTPUT);
}

int outputFanSpeed(bool staticEnabled, int staticSpeed, bool followEnabled,
                   PrinterFanSource source, const FanCurve &curve, const FanCurve &followCurve, float temperature) {
    if (staticEnabled) return clampFanSpeed(staticSpeed);
    if (followEnabled) return calculateFollowFanSpeed(followCurve, printerVariables.fans[static_cast<int>(source)].percent);
    return calculateFanSpeed(curve, temperature);
}

void fanloop(uint32_t now = millis()) {
    updatePostPrint(now);
    const float temperature = printerVariables.nozzletemp;
    int speed1 = outputFanSpeed(printerConfig.staticFan, printerConfig.staticFanSpeed,
        printerConfig.followPrinterFan, printerConfig.printerFanSource, printerConfig.fanGraph, printerConfig.followGraph, temperature);
    if (printerVariables.postPrint[0].active) speed1 = printerVariables.postPrint[0].speed;
    int speed2 = speed1;
    if (!printerConfig.fansSynchronized) {
        speed2 = outputFanSpeed(printerConfig.staticFan2, printerConfig.staticFanSpeed2,
            printerConfig.followPrinterFan2, printerConfig.printerFanSource2, printerConfig.fanGraph2, printerConfig.followGraph2, temperature);
        if (printerVariables.postPrint[1].active) speed2 = printerVariables.postPrint[1].speed;
    }
    // Elapsed time belongs to the PWM values applied on the previous call.
    const uint32_t elapsed = now - filterLastTick;
    filterLastTick = now;
    filters[0].update(filterKeys[0], elapsed, globalVariables.fanSpeed > 0, speed1 > 0, now);
    filters[1].update(filterKeys[1], elapsed, globalVariables.fanSpeed2 > 0, speed2 > 0, now);
    globalVariables.fanSpeed = speed1;
    globalVariables.fanSpeed2 = speed2;
    analogWrite(FanPower1, map(speed1, 0, 100, 0, 255));
    analogWrite(FanPower2, map(speed2, 0, 100, 0, 255));
}

#endif
