#pragma once

#include <Arduino.h>

constexpr uint32_t flashDuration = 450;

inline uint32_t calculateOffset(
    uint32_t position,
    uint32_t trackLength,
    uint32_t lapTime
) {

    if (trackLength == 0) {
        return 0;
    }

    return (uint64_t(position) * lapTime) / trackLength;
}

inline bool shouldLight(
    int32_t elapsedTime,
    uint32_t position,
    uint32_t trackLength,
    uint32_t lapTime
) {

    if (elapsedTime < 0 || lapTime == 0 ||
        trackLength == 0 || position >= trackLength) {
        return false;
    }

    uint32_t offset = calculateOffset(
        position,
        trackLength,
        lapTime
    );

    if (uint32_t(elapsedTime) < offset) {
        return false;
    }

    uint32_t timeSinceLight =
        (uint32_t(elapsedTime) - offset) % lapTime;

    return timeSinceLight < flashDuration;
}