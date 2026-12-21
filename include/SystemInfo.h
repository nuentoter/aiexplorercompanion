#pragma once
#include <stdint.h>
struct SystemInfo {
    const char* model;
    uint32_t cores, revision, mhz, flashBytes, heapBytes, minHeapBytes;
};
SystemInfo readSystemInfo();
