// KitchenAirBalance.ino
// Board: Arduino MKR WiFi 1010 (ABX00023). Serial Monitor: 115200 baud.
// Use a protected 1S 3.7 V LiPo on the board's battery connector.
// Upload with USB first. Unplug USB before powering from LiPo for OTG testing.
// Turn off battery power before reconnecting USB.
// Measure the physical +5V header against GND before attaching the 5 V loads.
// The PMIC status confirms boost mode only. It cannot measure the header voltage.
// PMS5003: Pimoroni breakout RX silk mark -> MKR D13 / Serial1 RX.
// I2C: SHT4x, SGP41 and OLED share SDA D11 and SCL D12.
// Encoder: CLK D2, DT D3.
// RGBW ring: DIN connected to D6 via two 220 Ω resistors in series (440 Ω total).

#include <Wire.h>
#include <Adafruit_SHT4x.h>
#include <SensirionI2CSgp41.h>
#include <VOCGasIndexAlgorithm.h>
#include <NOxGasIndexAlgorithm.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_NeoPixel.h>
#include <math.h>

#if !defined(ARDUINO_SAMD_MKRWIFI1010)
#error "Select Arduino MKR WiFi 1010 before compiling this sketch."
#endif

Adafruit_SHT4x sht;
SensirionI2CSgp41 sgp;
VOCGasIndexAlgorithm vocAlgorithm;
NOxGasIndexAlgorithm noxAlgorithm;
Adafruit_SSD1306 oled(128, 64, &Wire, -1);
constexpr uint8_t ringDataPin = 6;
constexpr uint8_t ringBrightness = 16;
Adafruit_NeoPixel ring(24, ringDataPin, NEO_GRBW + NEO_KHZ800);

bool shtFound, sgpFound, oledFound;
bool shtValid, gasValid, pmSeen;
float temperature, humidity;
uint16_t gasError;
int32_t voc, nox;
uint8_t conditioningSamples;
uint32_t startedAt, nextSample, lastPm;
bool lastClk;

// Comfort range and encoder setup stages.
int8_t comfortMin = 21;
int8_t comfortMax = 30;
uint8_t settingStage = 0;  // 0=normal, 1=minimum, 2=maximum
uint32_t settingLastTurn;

// Alarm and reminder latches prevent repeated alerts for one cooking cycle.
bool alarmLatched, alarmAcknowledged, cookingCycle;
bool cleanPrompt, cleanAcknowledged;
bool temperaturePrompt, temperatureAcknowledged;
uint32_t ignoreEncoderUntil;
uint8_t screenPage;
uint32_t lastRingFrame, lastRainbowFrame;
bool alertBlinkOn;

uint8_t pmFrame[32];
uint8_t pmBytesInFrame;
uint32_t pmUartBytes;
uint16_t pm1, pm25, pm10;

enum class Supply { Unavailable, External, BatteryBoost };
Supply startPower();
Supply supply = Supply::Unavailable;
const char* supplyDetail = "Check power input";

constexpr uint8_t pmicAddress = 0x6B;
constexpr uint8_t pmicPowerConfig = 0x01;  // REG01
constexpr uint8_t pmicStatus = 0x08;       // REG08
constexpr uint8_t powerModeMask = 0x30;   // REG01[5:4]
constexpr uint8_t boostMode = 0x20;
constexpr uint8_t watchdogReset = 0x40;
constexpr uint8_t vbusStatusMask = 0xC0;  // REG08[7:6]
constexpr uint8_t vbusOtg = 0xC0;
constexpr uint8_t externalPowerGood = 0x04;
uint8_t originalPowerConfig;

bool readPmic(uint8_t reg, uint8_t& value) {
  // SAMD Wire can mishandle one-byte requests (ArduinoCore-samd #741).
  // For REG01 and REG08, start one register earlier and discard the first byte.
  // This also avoids reading past REG08 into the read-to-clear fault register.
  Wire.beginTransmission(pmicAddress);
  Wire.write(uint8_t(reg - 1));
  if (Wire.endTransmission(false) != 0 ||
      Wire.requestFrom(pmicAddress, uint8_t(2)) != 2) return false;

  Wire.read();
  const int received = Wire.read();
  if (received < 0) return false;
  value = uint8_t(received);
  return true;
}

bool writePmic(uint8_t reg, uint8_t value) {
  Wire.beginTransmission(pmicAddress);
  Wire.write(reg);
  Wire.write(value);
  return Wire.endTransmission() == 0;
}

bool stopBoost() {
  // Q3 inverts the SAMD21 signal. HIGH disables the PMIC OTG input.
  digitalWrite(PIN_USB_HOST_ENABLE, HIGH);
  return writePmic(pmicPowerConfig, originalPowerConfig);
}

Supply startPower() {
  // Give the PMIC time to settle after disabling the OTG control pin at boot.
  delay(100);
  for (uint8_t attempt = 0; attempt < 2; ++attempt) {
    uint8_t status;
    if (!readPmic(pmicStatus, status)) {
      supplyDetail = "PMIC read failed";
      return Supply::Unavailable;
    }

    const uint8_t vbusStatus = status & vbusStatusMask;
    if ((status & externalPowerGood) && vbusStatus != vbusOtg) {
      return Supply::External;
    }
    // Do not request boost if the PMIC indicates an unresolved power state.
    if (vbusStatus != 0) {
      supplyDetail = "Check power input";
      return Supply::Unavailable;
    }
    if (!readPmic(pmicPowerConfig, originalPowerConfig)) {
      supplyDetail = "PMIC read failed";
      return Supply::Unavailable;
    }

    // Preserve SYS_MIN and the other configuration bits. Avoid replaying resets.
    originalPowerConfig &= 0x3F;
    const uint8_t boostConfig = (originalPowerConfig & ~powerModeMask) | boostMode;
    if (!writePmic(pmicPowerConfig, boostConfig)) {
      stopBoost();
      supplyDetail = "PMIC write failed";
      return Supply::Unavailable;
    }
    digitalWrite(PIN_USB_HOST_ENABLE, LOW);

    // TI specifies 220 ms for boost startup. Poll after that delay for up to 750 ms total.
    delay(250);
    for (uint8_t sample = 0; sample < 6; ++sample) {
      if (!readPmic(pmicStatus, status)) {
        stopBoost();
        supplyDetail = "PMIC read failed";
        return Supply::Unavailable;
      }
      if ((status & vbusStatusMask) == vbusOtg) return Supply::BatteryBoost;
      if (sample < 5) delay(100);
    }

    if (!stopBoost()) {
      supplyDetail = "PMIC write failed";
      return Supply::Unavailable;
    }
    supplyDetail = "OTG not detected";
    // Allow the rail to settle before the single startup retry.
    if (attempt == 0) delay(500);
  }
  return Supply::Unavailable;
}

bool keepPower() {
  uint8_t status;
  if (!readPmic(pmicStatus, status)) return false;

  const bool otgActive = (status & vbusStatusMask) == vbusOtg;
  if (supply == Supply::External) return (status & externalPowerGood) && !otgActive;
  if (!otgActive) return false;

  uint8_t config;
  if (!readPmic(pmicPowerConfig, config) ||
      (config & powerModeMask) != boostMode) return false;

  // Keep the PMIC watchdog enabled and service it while the sketch is running.
  const uint8_t refresh = (config & 0x3F) | watchdogReset;
  return writePmic(pmicPowerConfig, refresh) && writePmic(pmicPowerConfig, refresh);
}

bool responds(uint8_t address) {
  Wire.beginTransmission(address);
  return Wire.endTransmission() == 0;
}

float pmProgress() {
  if (!pmFresh() || pm25 <= 180) return 0.0f;
  return constrain((float(pm25) - 180.0f) / 820.0f, 0.0f, 1.0f);
}

float vocProgress() {
  if (!gasValid || voc <= 200) return 0.0f;
  return constrain((float(voc) - 200.0f) / 290.0f, 0.0f, 1.0f);
}

bool airIsClear() {
  return pmFresh() && gasValid && pm25 < 180 && voc < 200;
}

bool temperatureOutsideReminderRange() {
  return shtValid && (temperature < comfortMin - 2.0f ||
                      temperature > comfortMax + 2.0f);
}

void updateReminders() {
  const bool highAir = (pmFresh() && pm25 > 250) || (gasValid && voc > 320);
  if (highAir && !alarmLatched) {
    alarmLatched = true;
    alarmAcknowledged = false;
    cookingCycle = true;
    cleanPrompt = false;
    cleanAcknowledged = false;
  }

  if (alarmLatched && airIsClear()) {
    alarmLatched = false;
    alarmAcknowledged = false;
    if (cookingCycle) {
      cleanPrompt = true;
      cleanAcknowledged = false;
    }
    cookingCycle = false;
  }

  if (cleanPrompt && !airIsClear()) {
    cleanPrompt = false;
    cleanAcknowledged = false;
  }

  if (temperatureOutsideReminderRange()) {
    if (!temperaturePrompt) temperatureAcknowledged = false;
    temperaturePrompt = true;
  } else {
    temperaturePrompt = false;
    temperatureAcknowledged = false;
  }
}

void showRingSolid(uint8_t r, uint8_t g, uint8_t b) {
  ring.fill(ring.Color(r, g, b, 0));
  ring.show();
}

void showAirProgress(bool yellow) {
  const float progress = max(pmProgress(), vocProgress());
  const uint8_t lit = uint8_t(ceil(progress * 24.0f));
  for (uint8_t i = 0; i < 24; ++i) {
    if (i >= lit) {
      ring.setPixelColor(i, 0);
    } else if (yellow) {
      ring.setPixelColor(i, ring.Color(255, 212, 0, 0));
    } else {
      // Teal at the first segment and purple at full scale.
      const float blend = (lit <= 1) ? 0.0f : float(i) / float(lit - 1);
      const uint8_t r = uint8_t(0 + (148 - 0) * blend);
      const uint8_t g = uint8_t(153 + (101 - 153) * blend);
      const uint8_t b = uint8_t(153 + (217 - 153) * blend);
      ring.setPixelColor(i, ring.Color(r, g, b, 0));
    }
  }
  ring.show();
}

void updateRing() {
  if (supply == Supply::Unavailable) return;

  if (alarmLatched && !alarmAcknowledged) {
    if (millis() - lastRingFrame >= 350) {
      lastRingFrame = millis();
      alertBlinkOn = !alertBlinkOn;
      if (alertBlinkOn) showRingSolid(255, 0, 0);
      else showRingSolid(0, 0, 0);
    }
    return;
  }
  if (cleanPrompt && !cleanAcknowledged) {
    if (millis() - lastRingFrame >= 250) {
      lastRingFrame = millis();
      showRingSolid(0, 180, 0);
    }
    return;
  }
  if (alarmLatched) {
    // Show recovery progress only while an air-quality alarm is active.
    // Keep it visible in yellow when a comfort warning is also active.
    if (millis() - lastRingFrame >= 250) {
      lastRingFrame = millis();
      showAirProgress(temperaturePrompt);
    }
    return;
  }
  if (temperaturePrompt && !temperatureAcknowledged) {
    if (millis() - lastRingFrame >= 250) {
      lastRingFrame = millis();
      showRingSolid(255, 212, 0);  // Yellow comfort warning.
    }
    return;
  }
  if (settingStage != 0) {
    if (millis() - lastRingFrame >= 250) {
      lastRingFrame = millis();
      showRingSolid(0, 190, 255);  // Light blue while setting temperatures.
    }
    return;
  }

  // Rotate a rainbow around the ring during the five-second title screen.
  if (millis() - startedAt < 5000) {
    if (millis() - lastRainbowFrame < 40) return;
    lastRainbowFrame = millis();
    const uint16_t offset = uint16_t(millis() * 12UL);
    for (uint8_t i = 0; i < 24; ++i) {
      const uint16_t hue = uint16_t((uint32_t(i) * 65536UL / 24UL) + offset);
      ring.setPixelColor(i, ring.gamma32(ring.ColorHSV(hue, 255, 255)));
    }
    ring.show();
    return;
  }

  if (millis() - lastRingFrame < 250) return;
  lastRingFrame = millis();
  ring.clear();
  ring.show();
}

uint16_t readWord(uint8_t offset) {
  return (uint16_t(pmFrame[offset]) << 8) | pmFrame[offset + 1];
}

void readParticles() {
  if (supply == Supply::Unavailable) return;
  // Collect UART bytes as they arrive and validate each complete frame.
  while (Serial1.available() > 0) {
    const uint8_t value = Serial1.read();
    ++pmUartBytes;

    if (pmBytesInFrame == 0 && value != 0x42) continue;

    if (pmBytesInFrame == 1 && value != 0x4D) {
      pmBytesInFrame = (value == 0x42) ? 1 : 0;
      continue;
    }

    pmFrame[pmBytesInFrame++] = value;
    if (pmBytesInFrame == 4 && readWord(2) != 28) {
      pmBytesInFrame = 0;
      continue;
    }
    if (pmBytesInFrame < sizeof(pmFrame)) continue;

    pmBytesInFrame = 0;
    uint16_t checksum = 0;
    for (uint8_t i = 0; i < 30; ++i) checksum += pmFrame[i];
    if (checksum != readWord(30)) continue;

    // Use the atmospheric environment fields, in micrograms per cubic metre.
    pm1 = readWord(10);
    pm25 = readWord(12);
    pm10 = readWord(14);
    lastPm = millis();
    pmSeen = true;
  }
}

bool pmFresh() {
  return pmSeen && millis() - lastPm < 5000;
}

void sampleSensors() {
  sensors_event_t rhEvent, tempEvent;
  shtValid = shtFound && sht.getEvent(&rhEvent, &tempEvent);
  if (shtValid) {
    temperature = tempEvent.temperature;
    humidity = rhEvent.relative_humidity;
  }

  if (!sgpFound) return;

  // Use measured temperature and humidity for compensation when available.
  const uint16_t rhTicks = shtValid
    ? uint16_t(constrain(humidity, 0.0f, 100.0f) * 65535.0f / 100.0f + 0.5f)
    : 0x8000;
  const uint16_t tTicks = shtValid
    ? uint16_t((constrain(temperature, -45.0f, 130.0f) + 45.0f)
              * 65535.0f / 175.0f + 0.5f)
    : 0x6666;

  uint16_t rawVoc, rawNox;
  if (conditioningSamples < 10) {
    gasError = sgp.executeConditioning(rhTicks, tTicks, rawVoc);
    ++conditioningSamples;
    return;
  }

  gasError = sgp.measureRawSignals(rhTicks, tTicks, rawVoc, rawNox);
  gasValid = false;
  if (gasError == 0) {
    voc = vocAlgorithm.process(rawVoc);
    nox = noxAlgorithm.process(rawNox);
    gasValid = voc > 0 && nox > 0;
  }
}

void updateDisplay() {
  if (!oledFound) return;
  oled.clearDisplay();
  oled.setTextColor(SSD1306_WHITE);

  if (alarmLatched && !alarmAcknowledged) {
    // SSD1306 is monochrome; inverse text acts as the red-alert equivalent.
    oled.fillRect(0, 0, 128, 64, SSD1306_WHITE);
    oled.setTextColor(SSD1306_BLACK);
    oled.setTextSize(2);
    oled.setCursor(4, 8); oled.println("OPEN");
    oled.setCursor(4, 32); oled.println("WINDOW");
    oled.setTextSize(1);
    oled.setCursor(0, 54); oled.println("Turn knob to stop");
  } else if (cleanPrompt && !cleanAcknowledged) {
    oled.setTextSize(2);
    oled.setCursor(0, 2); oled.println("AIR");
    oled.setCursor(0, 25); oled.println("RECOVERED");
    oled.setTextSize(1);
    oled.setCursor(0, 53); oled.println("Turn knob to dismiss");
  } else if (temperaturePrompt && !temperatureAcknowledged) {
    oled.setTextSize(2);
    oled.setCursor(0, 2); oled.println("CLOSE");
    oled.setCursor(0, 25); oled.println("WINDOW");
    oled.setTextSize(1);
    oled.setCursor(0, 45); oled.println("Comfort range exceeded");
    oled.setCursor(0, 53); oled.println("Turn knob to dismiss");
  } else if (settingStage != 0) {
    oled.setTextSize(1);
    oled.setCursor(0, 0);
    oled.println(settingStage == 1 ? "SET MIN COMFORT TEMP" : "SET MAX COMFORT TEMP");
    oled.setTextSize(3);
    oled.setCursor(12, 20);
    oled.print(settingStage == 1 ? comfortMin : comfortMax);
    oled.println(" C");
    oled.setTextSize(1);
    oled.setCursor(0, 54); oled.println("Idle 3s = confirm");
  } else {
    const uint32_t elapsed = millis() - startedAt;
    if (elapsed < 5000) {
      oled.setTextSize(2);
      oled.setCursor(0, 8); oled.println("Kitchen");
      oled.setCursor(0, 34); oled.println("AirBalance");
    } else {
      screenPage = uint8_t(((elapsed - 5000) / 3000) % 3);
      if (screenPage == 0) {
        oled.setTextSize(1);
        oled.setCursor(0, 0); oled.println("TEMP / HUMIDITY");
        oled.setTextSize(2);
        oled.setCursor(0, 17);
        if (shtValid) {
          oled.print(temperature, 1); oled.println(" C");
          oled.print(humidity, 1); oled.println(" %RH");
        } else oled.println("Sensor unavailable");
        oled.setTextSize(1);
        oled.setCursor(0, 54); oled.print("Comfort ");
        oled.print(comfortMin); oled.print("-"); oled.print(comfortMax); oled.println(" C");
      } else if (screenPage == 1) {
        oled.setTextSize(1);
        oled.setCursor(0, 0); oled.println("PARTICULATE MATTER");
        if (pmFresh()) {
          oled.setTextSize(2);
          oled.setCursor(0, 14); oled.print("PM2.5 "); oled.println(pm25);
          oled.setCursor(0, 36); oled.print("PM10 "); oled.println(pm10);
          oled.setTextSize(1);
          oled.setCursor(0, 54); oled.println("ug/m3");
        } else {
          oled.setTextSize(2); oled.setCursor(0, 24); oled.println("Waiting PM");
        }
      } else {
        oled.setTextSize(1);
        oled.setCursor(0, 0); oled.println("GAS INDEX");
        oled.setTextSize(2);
        oled.setCursor(0, 18);
        if (gasValid) { oled.print("VOC "); oled.println(voc); }
        else oled.println("Warming up");
        oled.setTextSize(1);
        oled.setCursor(0, 52); oled.println("VOC index 1-500");
      }
    }
  }
  oled.display();
}

void checkControls() {
  const bool clk = digitalRead(2);
  if (lastClk == HIGH && clk == LOW) {
    const int8_t direction = digitalRead(3) == HIGH ? 1 : -1;
    lastClk = clk;
    const uint32_t turnTime = millis();

    // Consume the full turn that acknowledged a reminder.
    if ((int32_t)(turnTime - ignoreEncoderUntil) < 0) {
      // Ignore remaining encoder edges from the same turn.
    } else if (alarmLatched && !alarmAcknowledged) {
      alarmAcknowledged = true;
      ignoreEncoderUntil = turnTime + 700;
    } else if (cleanPrompt && !cleanAcknowledged) {
      cleanAcknowledged = true;
      ignoreEncoderUntil = turnTime + 700;
    } else if (temperaturePrompt && !temperatureAcknowledged) {
      temperatureAcknowledged = true;
      ignoreEncoderUntil = turnTime + 700;
    } else {
      if (settingStage == 0) settingStage = 1;
      if (settingStage == 1) {
        comfortMin = constrain(int(comfortMin) + direction, 0, int(comfortMax));
      } else {
        comfortMax = constrain(int(comfortMax) + direction, int(comfortMin), 45);
      }
      settingLastTurn = turnTime;
      Serial.print("Comfort range: "); Serial.print(comfortMin);
      Serial.print("-"); Serial.println(comfortMax);
    }
    updateDisplay();
    updateRing();
  } else {
    lastClk = clk;
  }

  if (settingStage != 0 && millis() - settingLastTurn >= 3000) {
    if (settingStage == 1) {
      settingStage = 2;
      settingLastTurn = millis();
      Serial.println("Minimum confirmed; set maximum.");
    } else {
      settingStage = 0;
      Serial.print("Comfort range confirmed: "); Serial.print(comfortMin);
      Serial.print("-"); Serial.println(comfortMax);
    }
    updateDisplay();
    updateRing();
  }
}

void report() {
  Serial.print((millis() - startedAt) / 1000);
  Serial.print(" s | PM1/2.5/10 (ug/m3): ");
  if (pmFresh()) {
    Serial.print(pm1); Serial.print('/');
    Serial.print(pm25); Serial.print('/');
    Serial.print(pm10);
  } else {
    Serial.print("waiting (UART bytes: ");
    Serial.print(pmUartBytes);
    Serial.print(')');
  }

  Serial.print(" | T (C) / RH (%): ");
  if (shtValid) {
    Serial.print(temperature, 1); Serial.print('/');
    Serial.print(humidity, 1);
  } else {
    Serial.print("unavailable");
  }

  Serial.print(" | VOC/NOx: ");
  if (!sgpFound) {
    Serial.print("not detected");
  } else if (gasError) {
    Serial.print("error "); Serial.print(gasError);
  } else if (gasValid) {
    Serial.print(voc); Serial.print('/');
    Serial.print(nox);
  } else {
    Serial.print("warming up");
  }

  Serial.print(" | Comfort range: ");
  Serial.print(comfortMin); Serial.print('-'); Serial.print(comfortMax);
  Serial.print(" C | Alarm: ");
  if (alarmLatched && !alarmAcknowledged) Serial.println("OPEN WINDOW");
  else if (alarmLatched) Serial.println("acknowledged; waiting for recovery");
  else if (cleanPrompt && !cleanAcknowledged) Serial.println("AIR RECOVERED");
  else if (temperaturePrompt && !temperatureAcknowledged) Serial.println("CLOSE WINDOW: comfort");
  else Serial.println("none");
}

void setup() {
  Serial.begin(115200);
  digitalWrite(PIN_USB_HOST_ENABLE, HIGH);
  pinMode(PIN_USB_HOST_ENABLE, OUTPUT);
  pinMode(ringDataPin, INPUT);  // Keep LED data undriven until 5 V is available.
  pinMode(2, INPUT_PULLUP);
  pinMode(3, INPUT_PULLUP);
  lastClk = digitalRead(2);

  Wire.begin();
  supply = startPower();
  if (supply != Supply::Unavailable) {
    Serial1.begin(9600);
    ring.begin();
    ring.setBrightness(ringBrightness);
    ring.clear(); ring.show();
  }

  shtFound = sht.begin(&Wire);
  sgp.begin(Wire);
  sgpFound = responds(0x59);
  const uint8_t oledAddress = responds(0x3C) ? 0x3C : (responds(0x3D) ? 0x3D : 0);
  oledFound = oledAddress != 0 && oled.begin(SSD1306_SWITCHCAPVCC, oledAddress);
  if (oledFound) {
    oled.setTextSize(1);
    oled.setTextColor(SSD1306_WHITE);
  }

  startedAt = millis();
  nextSample = startedAt;
  updateDisplay();
}

void loop() {
  readParticles();
  checkControls();

  const uint32_t now = millis();
  if ((int32_t)(now - nextSample) >= 0) {
    nextSample += 1000;
    if ((int32_t)(now - nextSample) >= 0) nextSample = now + 1000;

    if (supply != Supply::Unavailable && !keepPower()) {
      pinMode(ringDataPin, INPUT);
      Serial1.end();
      if (supply == Supply::BatteryBoost) stopBoost();
      supply = Supply::Unavailable;
      supplyDetail = "5V lost after start";
      pmSeen = false;
      Serial.println("5 V power lost. Power cycle after checking the supply.");
    }

    sampleSensors();
    readParticles();
    updateReminders();
    report();
    updateDisplay();
    updateRing();
  }

  // Refresh alert blinking and keep the normal screens on a 3-second cadence.
  updateRing();
  static uint32_t lastScreenUpdate = 0;
  if (millis() - lastScreenUpdate >= 250) {
    lastScreenUpdate = millis();
    updateDisplay();
  }
}
