// Minimal host mock of Arduino.h for native (PlatformIO env:native / clang++)
// unit testing. Provides a controllable millis() so scheduler timing can be
// tested without hardware.
#ifndef APS_EZTASK_MOCK_ARDUINO_H
#define APS_EZTASK_MOCK_ARDUINO_H

#include <stddef.h>
#include <stdint.h>

inline uint32_t& _mockMillisRef() {
  static uint32_t value = 0;
  return value;
}

inline uint32_t millis() { return _mockMillisRef(); }

// Test helpers (not part of the real Arduino API).
inline void mockSetMillis(uint32_t v) { _mockMillisRef() = v; }
inline void mockAdvanceMillis(uint32_t d) { _mockMillisRef() += d; }

#endif  // APS_EZTASK_MOCK_ARDUINO_H
