// Solar transformer monitor: Seeed XIAO nRF52840 + Wio-SX1262 + ADS1115 with three current clamps on
// the insulated low-voltage cables + a DS18B20 probe on the outside of the tank.
// Looks once a minute, and warns when the tank is too hot or a phase carries too much for a while.
// Sleeping, radio, LoRaWAN and settings are in sensor_node.h, which every sensor product shares.
#include <OneWire.h>

#include "sensor_node.h"

#include "clamps.h"
#include "transformer_logic.h"

constexpr uint8_t PIN_PROBE = D0;  // with 4.7 k to 3V3. Cut the XIAO's D0 pin when wiring by hand
constexpr uint32_t CONVERSION_MS = 400;  // the DS18B20 needs 375 ms for steps of 0.125 °C
constexpr int TRIES = 3;

OneWire probeBus(PIN_PROBE);
transformer::Probe probe;
transformer::Phase phases[3];
transformer::Watch watch;
transformer::News news;

// One measurement. There is only one probe on the wire, so it needs no address.
bool ask(int16_t& raw, uint8_t& config) {
  if (!probeBus.reset()) return false;
  probeBus.skip();
  probeBus.write(0x4E);  // write the scratchpad: two spare bytes and the resolution
  probeBus.write(0);
  probeBus.write(0);
  probeBus.write(transformer::kConfig);
  if (!probeBus.reset()) return false;
  probeBus.skip();
  probeBus.write(0x44);  // measure
  delay(CONVERSION_MS);

  uint8_t data[9];
  if (!probeBus.reset()) return false;
  probeBus.skip();
  probeBus.write(0xBE);
  for (uint8_t& b : data) b = probeBus.read();
  if (OneWire::crc8(data, 8) != data[8]) return false;
  raw = static_cast<int16_t>(data[1] << 8 | data[0]);
  config = data[4];  // all zeros, as from a short circuit, fails on this one
  return true;
}

bool fault() { return !(probe.good() && phases[0].good && phases[1].good && phases[2].good); }

void look() {
  int16_t raw = 0;
  uint8_t config = 0;
  bool answered = false;
  for (int i = 0; i < TRIES && !answered; i++) answered = ask(raw, config);
  probe.read(answered, raw, config);
  clamps::read(phases, setting(sensorlink::kClampAmps));

  transformer::Limits limits;
  limits.highC = setting(sensorlink::kHighC);
  limits.highAmps = setting(sensorlink::kHighAmps);
  limits.clampAmps = setting(sensorlink::kClampAmps);
  limits.delayMin = setting(sensorlink::kAlarmDelayMin);
  watch.look(phases, probe, limits, millis());
  news.look(watch.alarm(), fault());
}

// sensor_node.h asks this every SLEEP_STEP_MS while the sensor sleeps
bool reportNow() {
  look();
  return news.untold();
}

void reported(bool delivered) {
  if (delivered) news.told();
}

void prepareSensor() {
  pinMode(clamps::PIN_SDA_ADC, INPUT);
  delay(1500);  // the half supply's capacitor fills up
}

void measure(sensorlink::Report& report, float) {
  look();
  if (probe.good()) report.values.add(sensorlink::kTemperature, probe.value());
  // "No warning" is only said when everything could be read. These two come before the currents, so
  // that they are not the ones left behind when a slow LoRaWAN link has little room.
  if (!fault() || watch.alarm()) report.values.add(sensorlink::kAlarm, watch.alarm());
  report.values.add(sensorlink::kSensorFault, fault());
  const uint8_t codes[3] = {sensorlink::kPhase1, sensorlink::kPhase2, sensorlink::kPhase3};
  for (int i = 0; i < 3; i++) {
    if (phases[i].good) report.values.add(codes[i], lroundf(phases[i].amps * 10));
  }
}

void setup() { beginNode(); }
void loop() { runNode(); }
