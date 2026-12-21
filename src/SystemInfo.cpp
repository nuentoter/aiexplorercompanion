#include <Arduino.h>
#include "SystemInfo.h"
SystemInfo readSystemInfo() {
    return {ESP.getChipModel(), ESP.getChipCores(), ESP.getChipRevision(),
            ESP.getCpuFreqMHz(), ESP.getFlashChipSize(), ESP.getFreeHeap(), ESP.getMinFreeHeap()};
}
