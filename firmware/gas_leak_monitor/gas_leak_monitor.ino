// Gas leak monitor: Seeed XIAO nRF52840 + Wio-SX1262 + an MQ-6 gas sensor, a buzzer and a button.
//
// UNCERTIFIED PROOF OF CONCEPT. It must not replace a certified gas alarm. Not explosion-proof.
//
// The sensor, the buzzer and the button have a task of their own. So the alarm sounds without the
// receiver, and also while the radio is busy or somebody changes settings over USB. Radio, LoRaWAN
// and settings are in sensor_node.h, which every sensor product shares.
#include "converter.h"
#include "gas_watch.h"
#include "sensor_node.h"

// Between the gas sensor and LOAD_OHMS. The XIAO's D0 pin has to be cut before the radio board is
// plugged on, because that board has 10 kOhm from D0 to 3V3. See the README.
constexpr uint8_t PIN_GAS = D0;
constexpr uint8_t PIN_BUZZER = D6;  // signal pin of the buzzer board
constexpr uint8_t PIN_BUTTON = D7;  // to GND
constexpr const char* AIR_FILE = "/clean_air";

// What the alarm task has found, for the reports
struct News {
  bool warm, hasPercent, leak, mainsOn;
  gas::Fault fault;
  float percent, airToLearn;
};
News news = {};
volatile bool learnAsked = false, testAsked = false;  // by the button
volatile float learntOhms = 0;                        // for the alarm task to take over
volatile uint8_t shortBeeps = 0, longBeeps = 0;       // to play when nothing else sounds

News latest() {
  taskENTER_CRITICAL();
  const News copy = news;
  taskEXIT_CRITICAL();
  return copy;
}

// ---------- The alarm's own task ----------

gas::Watch watch;

bool chargerGives5V() { return NRF_POWER->USBREGSTATUS & POWER_USBREGSTATUS_VBUSDETECT_Msk; }

float readGasMv() {
  return withConverter([] {
    uint32_t sum = 0;
    for (int i = 0; i < 16; i++) sum += analogRead(PIN_GAS);
    return sum / 16.0f * 3000.0f / 4096.0f;
  });
}

void lookAtSensor(uint32_t now) {
  static bool mainsOn = false;
  static gas::Lasting lost;
  if (learntOhms > 0) {
    watch.learn(learntOhms);
    learntOhms = 0;
  }
  int32_t level = setting(sensorlink::kHighGasPercent);
  if (!sensorlink::settingInRange(sensorlink::kHighGasPercent, level)) level = 10;
  watch.look(readGasMv(), LOAD_OHMS, level, now);

  const bool charger = chargerGives5V();
  if (lost(!charger, now, 3000)) {
    if (mainsOn) longBeeps = 2;  // from now on the battery has to keep the sensor hot
    mainsOn = false;
  } else if (charger) {
    mainsOn = true;
  }
  const News found = {watch.warm(), watch.hasPercent(), watch.leak(), mainsOn, watch.fault(), watch.percent(), watch.airToLearn(now)};
  taskENTER_CRITICAL();
  news = found;
  taskEXIT_CRITICAL();
}

uint32_t testUntilTick = 0;

void lookAtButton(uint32_t tick, uint32_t now) {
  static uint32_t held = 0;  // ticks
  if (digitalRead(PIN_BUTTON) == LOW) {
    if (++held == 100) learnAsked = true;  // ten seconds
    return;
  }
  if (held >= 1 && held < 20) {
    if (watch.leak()) {
      watch.hush(now);
    } else {
      testUntilTick = tick + 21;
      testAsked = true;  // also sends a report, which tests the radio
    }
  }
  held = 0;
}

// Plays the beeps that answer the button or tell of a power cut.
bool answerNow() {
  static uint8_t left = 0, gap = 0;
  if (left > 0) return --left, true;
  if (gap > 0) return --gap, false;
  if (longBeeps > 0) {
    longBeeps = longBeeps - 1;
    left = 5;
  } else if (shortBeeps > 0) {
    shortBeeps = shortBeeps - 1;
    left = 1;
  } else {
    return false;
  }
  gap = 3;
  return --left, true;
}

// Runs every tenth of a second.
void alarmTick() {
  static uint32_t tick = 0;
  static bool batteryLow = false;
  const uint32_t now = millis();
  if (tick % 10 == 0) lookAtSensor(now);
  if (tick % 600 == 5) batteryLow = withConverter(readBatteryMv) < BATTERY_SAVE_MV;
  lookAtButton(tick, now);
  const gas::Condition condition = {watch.leak(), watch.hushed(), tick < testUntilTick, watch.fault(), batteryLow && !news.mainsOn};
  const bool sound = gas::soundNow(condition, tick) || (!watch.leak() && answerNow());
  digitalWrite(PIN_BUZZER, sound ? BUZZER_ON : !BUZZER_ON);
  tick++;
}

// If this task ever stops, the chip starts again after two minutes. Uploading a new program has to
// fit into that time too, because the watchdog goes on through a restart by software.
void startWatchdog() {
  NRF_WDT->CONFIG = WDT_CONFIG_SLEEP_Run << WDT_CONFIG_SLEEP_Pos;
  NRF_WDT->CRV = 120 * 32768 - 1;
  NRF_WDT->RREN = WDT_RREN_RR0_Msk;
  NRF_WDT->TASKS_START = 1;
}

void alarmTask() {
  alarmTick();
  NRF_WDT->RR[0] = WDT_RR_RR_Reload;
  delay(gas::kTick);
}

// ---------- What sensor_node.h asks for ----------

News measured = {}, told = {};
bool everTold = false, tellTest = false;
uint32_t toldAt = 0;

void prepareSensor() {
  digitalWrite(PIN_BUZZER, !BUZZER_ON);
  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_BUTTON, INPUT_PULLUP);
  digitalWrite(PIN_CHARGING_CURRENT, LOW);  // charge with 100 mA and not 50
  pinMode(PIN_CHARGING_CURRENT, OUTPUT);
  shortBeeps = 1;  // the buzzer works
}

// Remembers the resistance in clean air, if the sensor is steady. Two beeps: done. A long one: not now.
void learnCleanAir() {
  learnAsked = false;
  const float ohms = latest().airToLearn;
  if (ohms > 0 && writeFile(AIR_FILE, &ohms, sizeof(ohms))) {
    learntOhms = ohms;
    shortBeeps = 2;
  } else {
    longBeeps = 1;
  }
}

// Asked every second while the sensor sleeps.
bool reportNow() {
  if (learnAsked) learnCleanAir();
  if (testAsked) {
    testAsked = false;
    tellTest = true;
  }
  const News now = latest();
  if (tellTest || !everTold) return true;
  if (now.leak != told.leak || now.mainsOn != told.mainsOn || now.warm != told.warm) return true;
  if ((now.fault == gas::Fault::kNone) != (told.fault == gas::Fault::kNone)) return true;
  return now.leak && millis() - toldAt >= LEAK_REPEAT_MS;
}

void measure(sensorlink::Report& report, float) {
  measured = latest();
  // The alarm comes first, because a slow LoRaWAN link may leave out the last ones.
  report.values.add(sensorlink::kGasLeak, measured.leak);
  report.values.add(sensorlink::kSensorFault, measured.fault != gas::Fault::kNone);
  if (measured.hasPercent) report.values.add(sensorlink::kGasLel, lroundf(measured.percent * 10));
  report.values.add(sensorlink::kMainsOn, measured.mainsOn);
}

void reported(bool delivered) {
  tellTest = false;
  if (!delivered) return;
  told = measured;
  toldAt = millis();
  everTold = true;
}

void setup() {
  beginNode();
  float airOhms = 0;
  if (!readFile(AIR_FILE, &airOhms, sizeof(airOhms)) || !(airOhms >= gas::kLeastAirOhms && airOhms <= gas::kMostAirOhms)) airOhms = 0;
  watch.begin(millis(), airOhms);
  startWatchdog();
  Scheduler.startLoop(alarmTask, 1024, TASK_PRIO_NORMAL, "alarm");
}

void loop() { runNode(); }
