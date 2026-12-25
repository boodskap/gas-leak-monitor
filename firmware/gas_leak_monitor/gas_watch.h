// Turns the voltage of an MQ-6 gas sensor into a gas level, an alarm and faults, and decides when to
// beep. Plain C++ without Arduino, so that it can be tested on a computer. Times are in milliseconds.
//
// The gas level is a cautious estimate and not a measurement. MQ-6 sensors differ a lot, and nobody
// has calibrated this one with gas. The sums take the least sensitive sensor that its data sheet
// allows: in 2000 ppm of propane its resistance falls to 1/5 of that in clean air, and between 1000
// and 3000 ppm to 0.6. A usual sensor reacts more strongly, so it shows too much and warns early.
#pragma once
#include <math.h>
#include <stdint.h>

namespace gas {

constexpr uint32_t kSecond = 1000, kMinute = 60000;
constexpr uint32_t kWarmUp = 3 * kMinute;      // a cold sensor reads much too high
constexpr uint32_t kAlarmAfter = 5 * kSecond;  // gas for this long before the alarm
constexpr uint32_t kClearAfter = kMinute;      // clean for this long before the alarm ends
constexpr uint32_t kFaultAfter = 30 * kSecond;
constexpr uint32_t kDullAfter = 10 * kMinute;
constexpr uint32_t kHush = 5 * kMinute;        // how long the button silences an alarm

constexpr float kSupplyMv = 3300;      // the sensor and its resistor hang between 3V3 and GND
constexpr float kNoSensorMv = 15;      // a cold, broken or missing sensor lets almost nothing through
constexpr float kFullMv = 2950;        // end of the converter's range: a great deal of gas, or a short
// What clean air may give. The radio board has 10 kOhm from D0 to 3V3, beside the sensor. If the
// XIAO's D0 pin was not cut, the sensor seems to have 10 kOhm or less, whatever it does, and a leak
// would hardly show. The lower limit is above that, with room for the tolerance of all the parts.
constexpr float kLeastAirOhms = 13000, kMostAirOhms = 1000000;
constexpr float kDullTimes = 3;        // this many times the clean-air resistance is a fault
constexpr float kExplosivePpm = 14000; // lower explosive limit of butane, 1.4 %. Propane's is higher

inline float sensorOhms(float mv, float loadOhms) {
  if (mv < 1) mv = 1;
  if (mv > kSupplyMv - 1) mv = kSupplyMv - 1;
  return loadOhms * (kSupplyMv - mv) / mv;
}

// The gas level in % of the lower explosive limit, 0 to 100. See the note at the top.
inline float percentOfExplosive(float ohms, float airOhms) {
  const float slope = 0.465f;  // log(1 / 0.6) / log(3)
  const float ppm = 2000 * powf(5 * ohms / airOhms, -1 / slope);
  const float percent = ppm / kExplosivePpm * 100;
  return percent < 1 ? 0 : percent > 100 ? 100 : percent;
}

enum class Fault : uint8_t { kNone, kNotLearnt, kNoSensor, kDull, kTooLow };

// True once a condition has lasted long enough.
class Lasting {
 public:
  bool operator()(bool condition, uint32_t now, uint32_t longEnough) {
    if (!condition) return running_ = false;
    if (!running_) since_ = now;
    running_ = true;
    return now - since_ >= longEnough;
  }
 private:
  bool running_ = false;
  uint32_t since_ = 0;
};

class Watch {
 public:
  void begin(uint32_t now, float airOhms) {
    startedAt_ = steadySince_ = now;
    airOhms_ = airOhms;
  }

  // One look at the sensor, about every second.
  void look(float mv, float loadOhms, float alarmPercent, uint32_t now) {
    ohms_ = sensorOhms(mv, loadOhms);
    if (!warm_ && now - startedAt_ >= kWarmUp) {
      warm_ = true;
      startSteady(now);
    }
    if (!warm_) return;
    watchSteady(now);

    const bool full = mv >= kFullMv;  // this alarms even when clean air has not been learnt
    percent_ = full ? 100 : learnt() ? percentOfExplosive(ohms_, airOhms_) : 0;
    if (!leak_) {
      leak_ = high_(percent_ >= alarmPercent, now, kAlarmAfter);
    } else if (clean_(percent_ < 0.7f * alarmPercent, now, kClearAfter)) {
      leak_ = hushed_ = false;
      high_(false, now, 0);
    }
    if (hushed_ && (now - hushedAt_ >= kHush || percent_ >= 2 * hushedPercent_)) hushed_ = false;

    const bool gone = gone_(mv < kNoSensorMv, now, kFaultAfter);
    const bool dull = dull_(learnt() && ohms_ > kDullTimes * airOhms_, now, kDullAfter);
    // Too low for clean air and yet no alarm: D0 was not cut, or the sensor has changed
    const bool tooLow = tooLow_(!leak_ && ohms_ < kLeastAirOhms, now, kDullAfter);
    fault_ = gone ? Fault::kNoSensor : tooLow ? Fault::kTooLow : !learnt() ? Fault::kNotLearnt : dull ? Fault::kDull : Fault::kNone;
  }

  bool warm() const { return warm_; }
  bool learnt() const { return airOhms_ > 0; }
  bool leak() const { return leak_; }
  Fault fault() const { return fault_; }
  float percent() const { return percent_; }
  // Whether the level means anything: the sensor is warm, there, and knows clean air.
  bool hasPercent() const {
    return warm_ && learnt() && fault_ != Fault::kNoSensor && fault_ != Fault::kTooLow;
  }
  bool hushed() const { return hushed_; }

  void hush(uint32_t now) {
    if (!leak_) return;
    hushed_ = true;
    hushedAt_ = now;
    hushedPercent_ = percent_;
  }

  // The resistance to remember for clean air, or 0 when this is not the moment: the reading has to
  // be plausible and within 15 % for the last ten minutes.
  float airToLearn(uint32_t now) const {
    if (!warm_ || leak_ || now - steadySince_ < 10 * kMinute) return 0;
    if (ohms_ < kLeastAirOhms || ohms_ > kMostAirOhms) return 0;
    return ohms_;
  }
  void learn(float airOhms) { airOhms_ = airOhms; }

 private:
  void startSteady(uint32_t now) {
    steadySince_ = now;
    lowest_ = highest_ = ohms_;
  }
  void watchSteady(uint32_t now) {
    if (ohms_ < lowest_) lowest_ = ohms_;
    if (ohms_ > highest_) highest_ = ohms_;
    if (highest_ > 1.15f * lowest_) startSteady(now);
    // Forget slowly, so that a slow drift over days does not count
    if (now - steadySince_ >= 20 * kMinute) {
      startSteady(now);
      steadySince_ = now - 10 * kMinute;
    }
  }

  uint32_t startedAt_ = 0, hushedAt_ = 0, steadySince_ = 0;
  float airOhms_ = 0, ohms_ = 0, percent_ = 0, hushedPercent_ = 0, lowest_ = 0, highest_ = 0;
  bool warm_ = false, leak_ = false, hushed_ = false;
  Fault fault_ = Fault::kNone;
  Lasting high_, clean_, gone_, dull_, tooLow_;
};

// ---------- Sounds ----------
// Asked every tenth of a second for whether the buzzer should be on.

constexpr uint32_t kTick = 100;

struct Condition {
  bool leak, hushed, test;
  Fault fault;
  bool batteryLow;  // and nothing charges it
};

inline bool soundNow(const Condition& c, uint32_t tick) {
  if (c.test || (c.leak && !c.hushed)) return tick % 7 < 5;  // the alarm: long tones, short gaps
  if (c.leak) return tick % 100 == 0;                        // silenced, but gas is still there
  const uint32_t inMinute = tick % 600;
  if (c.batteryLow && (inMinute == 0 || inMinute == 3)) return true;
  const bool checkSensor = c.fault == Fault::kNoSensor || c.fault == Fault::kDull || c.fault == Fault::kTooLow;
  if (checkSensor && inMinute == 300) return true;
  // It is normal for the first two days, so it only reminds
  return c.fault == Fault::kNotLearnt && tick % 6000 == 300;
}

}  // namespace gas
