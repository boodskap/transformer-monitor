// Runs on a computer: tests/run.sh
#include <cstdio>
#include <cstdlib>

#include "../firmware/transformer_monitor/transformer_logic.h"

using namespace transformer;
static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)

constexpr float STEP = 2.048f / 32768;
static Samples wave(float rmsVolts, float offsetVolts) {
  Samples s;
  for (int i = 0; i < 51; i++) s.add(static_cast<int32_t>((offsetVolts + rmsVolts * sqrtf(2) * sinf(6.2831853f * 50 * i / 512)) / STEP));
  return s;
}
static Phase carrying(float amps) { Phase p; p.good = true; p.amps = amps; return p; }
static Probe at(int c) { Probe p; p.read(true, static_cast<int16_t>(c * 16), kConfig); return p; }

int main() {
  // Clamps: 0.333 V at the rating
  Phase p = phaseFrom(wave(0.333f / kAveragingGain, 0), STEP, 400, 0.333f, 0.005f);
  CHECK(p.good && fabsf(p.amps - 400) < 4);
  p = phaseFrom(wave(0.0333f / kAveragingGain, 0.02f), STEP, 200, 0.333f, 0.005f);
  CHECK(p.good && fabsf(p.amps - 20) < 0.4f);
  p = phaseFrom(wave(0.001f, 0), STEP, 400, 0.333f, 0.005f);
  CHECK(p.good && p.amps == 0);
  CHECK(!phaseFrom(wave(0, -1.65f), STEP, 400, 0.333f, 0.005f).good);     // wire off
  CHECK(!phaseFrom(wave(0.05f, -1.6f), STEP, 400, 0.333f, 0.005f).good);  // and picking up hum

  // Probe
  CHECK(tenths(0x0191) == 251 && tenths(-8) == -5);
  Probe t;
  CHECK(!t.good());
  t.read(true, kPowerUpRaw, kConfig);
  CHECK(!t.good());
  t.read(true, 84 * 16, kConfig);
  t.read(true, kPowerUpRaw, kConfig);
  CHECK(t.good() && t.value() == 850);
  t.read(true, 0, 0);
  CHECK(!t.good());

  // Warnings
  const Limits limits = {75, 140, 200, 10};
  const Phase quiet[3] = {carrying(50), carrying(60), carrying(0)};
  const uint32_t minute = 60000;
  Watch w;
  uint32_t now = 0xFFFFFFFFu - 5 * minute;  // the clock starts again in the middle
  w.look(quiet, at(76), limits, now);
  w.look(quiet, at(76), limits, now + 9 * minute);
  CHECK(!w.alarm());
  w.look(quiet, at(76), limits, now + 10 * minute);
  CHECK(w.alarm());
  w.look(quiet, at(73), limits, now + 11 * minute);
  CHECK(w.alarm());
  w.look(quiet, Probe(), limits, now + 12 * minute);  // a dead probe is no all-clear
  CHECK(w.alarm());
  w.look(quiet, at(72), limits, now + 13 * minute);
  CHECK(!w.alarm());
  // One phase over its limit. A short peak does not count
  Phase busy[3] = {carrying(50), carrying(150), carrying(0)};
  w = Watch();
  w.look(busy, at(50), limits, 0);
  w.look(quiet, at(50), limits, 5 * minute);
  w.look(busy, at(50), limits, 6 * minute);
  w.look(busy, at(50), limits, 15 * minute);
  CHECK(!w.alarm());
  w.look(busy, at(50), limits, 16 * minute);
  CHECK(w.alarm());
  busy[1].good = false;
  w.look(busy, at(50), limits, 17 * minute);
  CHECK(w.alarm());
  w.look(quiet, at(50), limits, 18 * minute);
  CHECK(!w.alarm());
  // No limit set: still a warning when the clamp itself is overloaded
  const Limits unset = {75, 5000, 200, 1};
  busy[1] = carrying(230);
  w = Watch();
  for (int i = 0; i < 5; i++) w.look(busy, at(50), unset, i * minute);
  CHECK(!w.alarm());
  busy[1] = carrying(250);
  for (int i = 5; i < 8; i++) w.look(busy, at(50), unset, i * minute);
  CHECK(w.alarm());

  // News
  News n;
  n.look(false, false);
  CHECK(!n.untold());
  n.look(true, false);
  CHECK(n.untold());
  n.told();
  n.look(true, true);
  n.look(true, false);
  n.look(true, true);
  n.look(true, false);  // a loose wire
  CHECK(!n.untold());
  n.look(true, true);
  n.look(true, true);
  CHECK(n.untold());

  std::printf(failures ? "%d checks failed\n" : "Logic: all checks passed\n", failures);
  return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
