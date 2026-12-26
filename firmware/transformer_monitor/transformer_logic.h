// What the transformer monitor works out: the current from the clamps' samples, whether a clamp's wire
// or the probe can be believed, and when to warn. No Arduino code, so it can be tested on a computer.
#pragma once
#include <math.h>
#include <stdint.h>

namespace transformer {

// ---------- Clamps ----------

// Samples of one clamp, in steps of the converter
class Samples {
 public:
  void add(int32_t sample) {
    count_++;
    sum_ += sample;
    squares_ += static_cast<int64_t>(sample) * sample;
    const int32_t size = sample < 0 ? -sample : sample;
    if (size > peak_) peak_ = size;
  }
  int32_t peak() const { return peak_; }
  float mean() const { return count_ ? static_cast<float>(static_cast<double>(sum_) / count_) : 0; }
  float rms() const {  // without the mean, which carries no current
    if (count_ == 0) return 0;
    const double mean = static_cast<double>(sum_) / count_;
    const double variance = static_cast<double>(squares_) / count_ - mean * mean;
    return variance > 0 ? static_cast<float>(sqrt(variance)) : 0;
  }

 private:
  uint32_t count_ = 0;
  int64_t sum_ = 0, squares_ = 0;
  int32_t peak_ = 0;
};

// The ADS1115 averages over each sample of 1/860 s, which takes 0.55% off a 50 Hz wave.
constexpr float kAveragingGain = 1.0056f;
// 1 Mohm pulls each input to GND. A clamp that is there holds it at the half supply. When a wire is
// broken, the input falls by 1.65 V.
constexpr float kMostOffsetVolts = 0.1f;

struct Phase {
  bool good = false;
  float amps = 0;  // only when good
};

// `stepVolts` for each step of the converter, for a clamp that gives `fullVolts` at `clampAmps`.
inline Phase phaseFrom(const Samples& s, float stepVolts, int32_t clampAmps, float fullVolts, float smallestShare) {
  Phase p;
  if (fabsf(s.mean() * stepVolts) > kMostOffsetVolts) return p;
  p.good = true;
  const float share = s.rms() * stepVolts * kAveragingGain / fullVolts;
  p.amps = share < smallestShare ? 0 : share * clampAmps;
  return p;
}

// ---------- Probe ----------

constexpr int16_t kPowerUpRaw = 0x0550;  // 85 °C: what a DS18B20 holds before its first measurement
constexpr uint8_t kConfig = 0x5F;        // 11 bits, steps of 0.125 °C, as the sketch sets it

// Raw DS18B20 reading (sixteenths of a degree) to tenths, rounded.
inline int16_t tenths(int16_t raw) {
  const int32_t scaled = static_cast<int32_t>(raw) * 10;
  return static_cast<int16_t>((scaled + (scaled < 0 ? -8 : 8)) / 16);
}

// A tank can really reach 85 °C, which is also what a probe shows that has not measured. So 85 only
// counts when the reading before it was close by.
class Probe {
 public:
  // `answered` is false when the probe was silent or its checksum was wrong.
  void read(bool answered, int16_t raw, uint8_t config) {
    good_ = answered && config == kConfig && raw >= -55 * 16 && raw <= 125 * 16 && (raw != kPowerUpRaw || near85());
    if (good_) last_ = tenths(raw);
    known_ = good_;
  }
  bool good() const { return good_; }
  int16_t value() const { return last_; }  // tenths of a degree, only when good()

 private:
  bool near85() const { return known_ && last_ >= 800 && last_ <= 900; }
  bool good_ = false, known_ = false;
  int16_t last_ = 0;
};

// ---------- Warnings ----------

// True once a value has been over its limit for a while. It ends below `back`, which lies under the
// limit. Call it only with values that were really measured: then a broken wire is no all-clear.
class TooHigh {
 public:
  void look(float value, float limit, float back, uint32_t nowMs, uint32_t delayMs) {
    if (value <= back) {
      over_ = alarm_ = false;
    } else if (value > limit && !over_) {
      over_ = true;
      since_ = nowMs;
    }
    if (over_ && nowMs - since_ >= delayMs) alarm_ = true;
  }
  bool alarm() const { return alarm_; }

 private:
  bool over_ = false, alarm_ = false;
  uint32_t since_ = 0;
};

struct Limits {
  int32_t highC, highAmps, clampAmps, delayMin;
};

constexpr float kDegreesBack = 3;
constexpr float kAmpsBack = 0.95f;
// Above this share of its rating a clamp can't be trusted any more, so that is a warning too
constexpr float kClampOverload = 1.2f;

class Watch {
 public:
  void look(const Phase phases[3], const Probe& probe, const Limits& limits, uint32_t nowMs) {
    const uint32_t delayMs = static_cast<uint32_t>(limits.delayMin) * 60000;
    if (probe.good()) hot_.look(probe.value() / 10.0f, limits.highC, limits.highC - kDegreesBack, nowMs, delayMs);
    const float most = limits.clampAmps * kClampOverload;
    const float highAmps = limits.highAmps < most ? limits.highAmps : most;
    for (int i = 0; i < 3; i++) {
      if (phases[i].good) loaded_[i].look(phases[i].amps, highAmps, highAmps * kAmpsBack, nowMs, delayMs);
    }
  }
  bool alarm() const { return hot_.alarm() || loaded_[0].alarm() || loaded_[1].alarm() || loaded_[2].alarm(); }

 private:
  TooHigh hot_, loaded_[3];
};

// ---------- What to tell at once ----------

// A warning is told as soon as it starts or ends. A fault has to be there, or gone, for two looks in
// a row, so that a loose wire does not send a report every minute.
class News {
 public:
  void look(bool alarm, bool fault) {
    if (alarm != alarm_) untold_ = true;
    alarm_ = alarm;
    if (fault != lastFault_) {
      lastFault_ = fault;
    } else if (fault != fault_) {
      fault_ = fault;
      untold_ = true;
    }
  }
  bool untold() const { return untold_; }
  void told() { untold_ = false; }

 private:
  bool alarm_ = false, fault_ = false, lastFault_ = false, untold_ = false;
};

}  // namespace transformer
