// Runs the sketch itself against a pretend sensor, charger, button and radio link: tests/run.sh
#include <cstdio>
#include <cstdlib>
#include <vector>

#include "gas_leak_monitor.ino"

uint32_t fakeMs = 0;
FakePower fakePower = {1};
FakeConverter fakeConverter = {0};
FakeWatchdog fakeWatchdog = {};
FakeScheduler Scheduler;
uint16_t fakeBatteryMv = 4100;
int32_t fakeLevel = 10;
float fakeFile = 0;

static float ohms = 60000;  // of the pretend sensor
static float loadOhms = LOAD_OHMS, pullOhms = 10000;
static bool uncut = false;  // the radio board's 10 kOhm from D0 to 3V3 is still connected
static bool pressed = false, buzzing = false;
void digitalWrite(uint8_t pin, uint8_t level) { if (pin == PIN_BUZZER) buzzing = level == BUZZER_ON; }
int digitalRead(uint8_t) { return pressed ? LOW : HIGH; }
int analogRead(uint8_t) {
  const float upper = uncut ? 1 / (1 / ohms + 1 / pullOhms) : ohms;
  const float mv = 3300.0f * loadOhms / (loadOhms + upper);
  return mv >= 3000 ? 4095 : static_cast<int>(mv / 3000 * 4096);
}

static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)

struct Told { int leak, fault, gas, mains; };
static std::vector<Told> heard;
static bool listening = true;
static uint32_t roundAt = 0;
static long sounded = 0, ticks = 0, starts = 0;

static void round() {
  sensorlink::Report r;
  measure(r, 25);
  CHECK(r.values.list[0].code == sensorlink::kGasLeak);
  if (listening) heard.push_back({r.values.get(sensorlink::kGasLeak, 9), r.values.get(sensorlink::kSensorFault, 9), r.values.get(sensorlink::kGasLel, -1), r.values.get(sensorlink::kMainsOn, 9)});
  reported(listening);
  roundAt = millis();
}
static void run(uint32_t ms) {
  const uint32_t start = millis();
  while (millis() - start < ms) {
    const bool before = buzzing;
    alarmTick();
    ticks++;
    sounded += buzzing;
    starts += buzzing && !before;
    // As sensor_node.h does: asks every second, waits 5 s between reports, and reports every ten minutes
    if (ticks % 10 == 0 && ((reportNow() && millis() - roundAt >= 5000) || millis() - roundAt >= 600000)) round();
    delay(gas::kTick);
  }
}
static void forget() { heard.clear(); sounded = ticks = starts = 0; }
static void press(uint32_t ms) { pressed = true; run(ms); pressed = false; run(100); }
static void restart(float air) {
  watch = gas::Watch();
  watch.begin(millis(), air);
  fakeFile = air;
  news = told = measured = {};
  everTold = false;
  testUntilTick = 0;
  learnAsked = testAsked = tellTest = false;
  forget();
}

int main() {
  using gas::kMinute;
  // The sums: a sensor that is just good enough reads right, a usual one reads too much
  CHECK(gas::percentOfExplosive(60000, 60000) == 0);
  CHECK(fabsf(gas::percentOfExplosive(10000, 50000) - 2000 / 14000.0f * 100) < 0.1f);
  CHECK(fabsf(gas::sensorOhms(1650, 10000) - 10000) < 1);

  // First time on: warms up quietly, then says that it does not know clean air yet
  setup();
  ohms = 3000;  // cold sensors read high
  run(2 * kMinute);
  CHECK(starts == 1 && !watch.leak() && heard.size() == 1);
  ohms = 60000;
  run(2 * kMinute);
  CHECK(heard.back().fault == 1 && heard.back().leak == 0 && heard.back().gas == -1);
  forget();
  run(30 * kMinute);
  CHECK(starts == 3);  // reminds every ten minutes
  // Learns only from steady air
  ohms = 40000; run(kMinute);
  press(10500); run(3000);
  CHECK(fakeFile == 0 && !watch.learnt());
  ohms = 60000; run(12 * kMinute);
  press(10500); run(3000);
  CHECK(watch.learnt() && fabsf(fakeFile - 60000) < 600);
  run(kMinute);
  CHECK(heard.back().fault == 0 && heard.back().gas == 0);
  forget();
  run(60 * kMinute);
  CHECK(starts == 0 && heard.size() >= 5 && heard.size() <= 7);

  // A leak: sounds and is told within seconds, and told again every two minutes
  forget();
  ohms = 60000 / 5.0f;  // 2000 ppm for the least sensitive sensor, 14 % of the explosive level
  run(12000);
  CHECK(watch.leak() && buzzing | (sounded > 20));
  CHECK(heard.size() == 1 && heard[0].leak == 1 && heard[0].gas >= 135 && heard[0].gas <= 150);
  run(10 * kMinute);
  CHECK(heard.size() >= 5 && heard.size() <= 7);
  CHECK(sounded > 0.6 * ticks);
  // Silenced for five minutes, with a chirp every ten seconds
  press(300);
  forget();
  run(4 * kMinute);
  CHECK(starts >= 23 && starts <= 25 && sounded == starts && heard.back().leak == 1);
  run(kMinute + 5000); forget(); run(10000);
  CHECK(sounded > 60);
  // Silenced, but the gas gets much stronger: sounds again
  press(300); run(5000);
  ohms = 3000; run(2000); forget(); run(10000);
  CHECK(sounded > 60 && heard.size() <= 1);
  // Clean for a minute: over
  ohms = 60000; run(50000);
  CHECK(watch.leak());
  run(20000);
  CHECK(!watch.leak() && heard.back().leak == 0);
  forget(); run(5 * kMinute);
  CHECK(sounded == 0);

  // A whiff of three seconds is no alarm
  ohms = 5000; run(3000); ohms = 60000; run(10000);
  CHECK(!watch.leak() && sounded == 0);
  // Gas that comes back within the minute does not end the alarm
  ohms = 5000; run(20000); ohms = 60000; run(40000); ohms = 5000; run(20000); ohms = 60000; run(50000);
  CHECK(watch.leak());
  run(20000);
  CHECK(!watch.leak());

  // Nobody listens: it sounds all the same
  listening = false; forget();
  ohms = 5000; run(kMinute);
  CHECK(sounded > 300 && heard.empty());
  listening = true; ohms = 60000; run(3 * kMinute);

  // Sensor pulled off or cold: a fault, a chirp each minute, no reading
  forget();
  ohms = 1e9; run(40000);
  CHECK(heard.back().fault == 1 && heard.back().gas == -1 && heard.back().leak == 0);
  forget(); run(10 * kMinute);
  CHECK(starts == 10);
  ohms = 60000; run(40000);
  CHECK(heard.back().fault == 0);
  // Far less sensitive than before, or a weak heater: a fault after ten minutes
  ohms = 200000; run(11 * kMinute);
  CHECK(watch.fault() == gas::Fault::kDull && heard.back().fault == 1);
  ohms = 60000; run(kMinute);
  // Short circuit: loud
  ohms = 1; run(10000);
  CHECK(watch.leak() && watch.percent() == 100);
  ohms = 60000; run(2 * kMinute);

  // Power cut: two long beeps, told; quiet until the battery is low, then two chirps a minute, never none
  forget();
  fakePower.USBREGSTATUS = 0; run(10000);
  CHECK(starts == 2 && heard.size() == 1 && heard[0].mains == 0);
  forget(); run(10 * kMinute);
  CHECK(starts == 0);
  fakeBatteryMv = 3500; run(kMinute); forget(); run(10 * kMinute);
  CHECK(starts == 20);
  fakeBatteryMv = 3200; ohms = 5000; run(10000); forget(); run(10000);
  CHECK(sounded > 60);
  ohms = 60000; run(2 * kMinute);
  fakePower.USBREGSTATUS = 1; fakeBatteryMv = 3700; run(10000);
  CHECK(heard.back().mains == 1);
  run(kMinute); forget(); run(5 * kMinute);
  CHECK(starts == 0);

  // The button: a short press sounds the alarm for two seconds and sends a report
  forget();
  press(300); run(9000);
  CHECK(sounded >= 13 && sounded <= 16 && heard.size() == 1 && heard[0].leak == 0);
  // It cannot learn while there is gas
  const float before = fakeFile;
  ohms = 8000; run(20 * kMinute);
  press(10500); run(2000);
  CHECK(fakeFile == before);

  // A nonsense level falls back to 10, and a setting of 50 is obeyed
  fakeLevel = 0; run(2000); CHECK(watch.leak());
  ohms = 60000; run(2 * kMinute);
  fakeLevel = 50; ohms = 12000; run(kMinute); CHECK(!watch.leak());
  fakeLevel = 10; ohms = 60000; run(2 * kMinute);

  // Without clean air learnt, a very strong signal still alarms
  restart(0);
  ohms = 60000; run(4 * kMinute);
  ohms = 500; run(10000);
  CHECK(watch.leak());

  // Restarted in the middle of a leak: sounds again after the warm-up
  restart(60000);
  ohms = 8000; run(2 * kMinute);
  CHECK(!watch.leak());
  run(75000);
  CHECK(watch.leak());

  // The chip's clock starts again at 0 after 49.7 days
  ohms = 60000; run(3 * kMinute);
  fakeMs = 0xFFFFFFFFu - 20000; roundAt = fakeMs;
  run(15000); forget();
  ohms = 8000; run(10 * kMinute);
  CHECK(watch.leak() && sounded > 0.6 * ticks - 100);
  ohms = 60000; run(2 * kMinute);
  CHECK(!watch.leak());

  // The harmless check in the README: 47 kOhm stands for clean air, and 10 kOhm beside it for gas
  restart(47000);
  ohms = 47000; run(5 * kMinute);
  CHECK(!watch.leak() && watch.fault() == gas::Fault::kNone);
  ohms = 1 / (1 / 47000.0f + 1 / 10000.0f); run(7000);
  CHECK(watch.leak() && watch.percent() > 15 && watch.percent() < 25);
  ohms = 47000; run(70000);
  CHECK(!watch.leak());
  ohms = 1e9; run(40000);
  CHECK(watch.fault() == gas::Fault::kNoSensor);

  // The XIAO's D0 pin was not cut. Clean air must never be learnt, and it must be a fault, with any
  // sensor or none, and with resistors 5 % off
  uncut = true;
  for (float pull : {9500.0f, 10500.0f}) for (float load : {9500.0f, 10500.0f}) for (float air : {15000.0f, 47000.0f, 60000.0f, 1e9f}) {
    pullOhms = pull; loadOhms = load; ohms = air;
    restart(0);
    run(4 * kMinute);
    CHECK(heard.back().fault == 1 && heard.back().gas == -1);
    run(11 * kMinute);
    press(10500); run(3000);
    CHECK(fakeFile == 0 && !watch.learnt() && watch.fault() == gas::Fault::kTooLow);
    forget(); run(10 * kMinute);
    CHECK(starts == 10 && heard.back().fault == 1);
    // Clean air was learnt with a cut pin, and then the boards were changed: an alarm or a fault
    for (float learnt : {13500.0f, 20000.0f, 47000.0f, 200000.0f}) {
      restart(learnt); run(14 * kMinute);
      CHECK(watch.leak() || (watch.fault() == gas::Fault::kTooLow && heard.back().fault == 1 && heard.back().gas == -1));
    }
  }
  pullOhms = 10000; loadOhms = LOAD_OHMS;
  // An older program could learn it: 60 kOhm looked like 8.6. That value is thrown away at the start
  fakeFile = 8571; watch = gas::Watch(); setup();
  CHECK(!watch.learnt());
  uncut = false;

  std::printf(failures ? "%d checks failed\n" : "Sketch: all checks passed\n", failures);
  return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
