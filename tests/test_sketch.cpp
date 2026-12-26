// Runs the sketch itself against a pretend converter and probe. Runs on a computer: tests/run.sh
#include <cstdio>
#include <cstdlib>

#include "transformer_monitor.ino"

double fakeMs = 0;
int32_t fakeHighAmps = 5000;
FakeProbe fakeProbe;
FakeClamp fakeClamps[3];
bool fakeConverter = true;

static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)

static void currents(float a, float b, float c) {
  const float amps[3] = {a, b, c};
  for (int i = 0; i < 3; i++) fakeClamps[i].volts = amps[i] / 400 * 0.333f;
}
static bool near(int32_t value, int32_t expected) { return abs(value - expected) <= expected / 50 + 1; }
static sensorlink::Report report() {
  sensorlink::Report r;
  measure(r, 25);
  reported(true);
  return r;
}
// Sleeps so many minutes. Returns after how many it wanted to report, or 0.
static int minutes(int n) {
  for (int i = 1; i <= n; i++) {
    delay(SLEEP_STEP_MS);
    if (reportNow()) return i;
  }
  return 0;
}

int main() {
  using namespace sensorlink;
  fakeProbe.raw = 45 * 16;
  currents(120, 95.5f, 300);
  setup();
  Report r = report();
  CHECK(r.values.count == 6 && r.values.list[0].code == kTemperature && r.values.list[0].value == 450);
  CHECK(r.values.get(kAlarm, 9) == 0 && r.values.get(kSensorFault, 9) == 0);
  CHECK(near(r.values.get(kPhase1, 0), 1200) && near(r.values.get(kPhase2, 0), 955) && near(r.values.get(kPhase3, 0), 3000));
  CHECK(minutes(30) == 0);

  // Too hot: told by itself after ten minutes, and again when it is over
  fakeProbe.raw = 80 * 16;
  int m = minutes(30);
  CHECK(m >= 10 && m <= 12);
  r = report();
  CHECK(r.values.get(kAlarm, 9) == 1 && r.values.get(kTemperature, 0) == 800);
  CHECK(minutes(10) == 0);
  // A dead probe meanwhile: a fault, no temperature, and the warning stays
  fakeProbe.there = false;
  CHECK(minutes(5) == 2);
  r = report();
  CHECK(r.values.get(kTemperature, -1) == -1 && r.values.get(kAlarm, 9) == 1 && r.values.get(kSensorFault, 0) == 1);
  fakeProbe.there = true;
  fakeProbe.raw = 60 * 16;
  CHECK(minutes(5) == 1);
  r = report();
  CHECK(r.values.get(kAlarm, 9) == 0 && r.values.get(kSensorFault, 9) == 0);
  minutes(3);
  report();

  // Too much current in one phase
  fakeHighAmps = 139;
  currents(100, 150, 120);
  m = minutes(30);
  CHECK(m >= 10 && m <= 12 && report().values.get(kAlarm, 9) == 1);
  currents(100, 100, 120);
  CHECK(minutes(5) == 1 && report().values.get(kAlarm, 9) == 0);

  // A clamp's wire breaks: that phase is left out, the others go on, and no all-clear is sent
  fakeClamps[1].there = false;
  CHECK(minutes(5) == 2);
  r = report();
  CHECK(r.values.count == 4 && r.values.get(kPhase2, -1) == -1 && near(r.values.get(kPhase3, 0), 1200) && r.values.get(kSensorFault, 0) == 1);
  // The converter does not answer
  fakeConverter = false;
  r = report();
  CHECK(r.values.count == 2 && r.values.get(kTemperature, 0) == 600 && r.values.get(kSensorFault, 0) == 1);

  std::printf(failures ? "%d checks failed\n" : "Sketch: all checks passed\n", failures);
  return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
