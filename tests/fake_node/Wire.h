// A pretend ADS1115 with three clamps. Each gives a 50 Hz wave, or falls to GND when its wire is off.
#pragma once
#include "Arduino.h"

struct FakeClamp {
  bool there = true;
  float volts = 0;  // effective
};
extern FakeClamp fakeClamps[3];
extern bool fakeConverter;

class FakeWire {
 public:
  void setPins(uint8_t, uint8_t) {}
  void begin() {}
  void end() {}
  void setClock(uint32_t) {}
  void beginTransmission(uint8_t) { sent_ = 0; }
  void write(uint8_t b) { bytes_[sent_++] = b; }
  int endTransmission() {
    if (!fakeConverter) return 2;
    if (sent_ == 3) {  // a new sample
      const uint16_t config = static_cast<uint16_t>(bytes_[1] << 8 | bytes_[2]);
      const int clamp = (config >> 12 & 7) - 1, gain = config >> 9 & 7;
      const double full = gain == 5 ? 0.256 : gain == 2 ? 2.048 : 0;
      const FakeClamp& c = fakeClamps[clamp];
      double v = c.there ? c.volts * sqrt(2.0) * sin(2 * M_PI * 50 * fakeMs / 1000) : -1.65;
      v = v / full * 32768;
      result_ = static_cast<int16_t>(v > 32767 ? 32767 : v < -32768 ? -32768 : v);
    }
    return 0;
  }
  size_t requestFrom(uint8_t, size_t n) { at_ = 0; return fakeConverter ? n : 0; }
  int read() { return at_++ == 0 ? static_cast<uint8_t>(result_ >> 8) : static_cast<uint8_t>(result_); }

 private:
  uint8_t bytes_[4];
  int sent_ = 0, at_ = 0;
  int16_t result_ = 0;
};
static FakeWire Wire;
