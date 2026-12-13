// KitchenAirBalance_IntegrationTest_Battery.ino
// Board: Arduino MKR WiFi 1010 (ABX00023). Serial Monitor: 115200 baud.
// Use a protected 1S 3.7 V LiPo on the board's battery connector.
// Upload with USB first. Unplug USB before powering from LiPo for OTG testing.
// Turn off battery power before reconnecting USB.
// Measure the physical +5V header against GND before attaching the 5 V loads.
// The PMIC status confirms boost mode only. It cannot measure the header voltage.
// PMS5003: Pimoroni breakout RX silk mark -> MKR D13 / Serial1 RX.
// I2C: SHT41, SGP41 and OLED share SDA D11 and SCL D12.
// Encoder: CLK D2, DT D3, SW D4.
// RGBW ring: DIN connected to D6 via two 220 Ω resistors in series (440 Ω total).

#include <Wire.h>
#include <Adafruit_SHT4x.h>
#include <SensirionI2CSgp41.h>
#include <VOCGasIndexAlgorithm.h>
#include <NOxGasIndexAlgorithm.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_NeoPixel.h>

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
uint8_t conditioningSamples, page;
uint8_t colour = 1;  // Start with a dim red ring.

uint32_t startedAt, nextSample, lastPm, buttonChangedAt;
bool lastClk, rawButton = HIGH, stableButton = HIGH;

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

void updateRing() {
  if (supply == Supply::Unavailable) return;
  const uint32_t colours[] = {
    ring.Color(0, 0, 0),
    ring.Color(255, 0, 0),
    ring.Color(0, 255, 0),
    ring.Color(0, 0, 255)
  };
  const char* names[] = {"off", "red", "green", "blue"};
  ring.fill(colours[colour]);
  ring.show();
  Serial.print("Ring test: ");
  Serial.println(names[colour]);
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
  oled.setCursor(0, 0);

  if (page == 0) {
    oled.println("PARTICLES (ug/m3)");
    if (supply == Supply::Unavailable) {
      oled.println("PMS / LED inactive");
    } else if (pmFresh()) {
      oled.print("PM1.0 "); oled.println(pm1);
      oled.print("PM2.5 "); oled.println(pm25);
      oled.print("PM10  "); oled.println(pm10);
    } else {
      oled.println("Waiting for PM data");
      oled.print("UART bytes: "); oled.println(pmUartBytes);
    }
  } else if (page == 1) {
    oled.println("GAS INDEX");
    if (!sgpFound) {
      oled.println("SGP41 not found");
    } else if (gasError) {
      oled.print("Read error: "); oled.println(gasError);
    } else if (!gasValid) {
      oled.println("Warming up...");
    } else {
      oled.print("VOC "); oled.println(voc);
      oled.print("NOx "); oled.println(nox);
    }
  } else {
    oled.println("INDOOR COMFORT");
    if (shtValid) {
      oled.print("Temp "); oled.print(temperature, 1); oled.println(" C");
      oled.print("RH   "); oled.print(humidity, 1); oled.println(" %");
    } else {
      oled.println("No SHT4x reading");
    }
  }

  oled.setCursor(0, 48);
  if (supply == Supply::BatteryBoost) oled.println("Power: LiPo boost");
  else if (supply == Supply::External) oled.println("Power: external 5V");
  else oled.println("Power: 5V unavailable");
  oled.println(supply == Supply::Unavailable ? supplyDetail : "Turn:page Press:LED");
  oled.display();
}

void checkControls() {
  const bool clk = digitalRead(2);
  if (lastClk == HIGH && clk == LOW) {
    page = (page + (digitalRead(3) == HIGH ? 1 : 2)) % 3;
    Serial.print("Encoder page: ");
    Serial.println(page + 1);
    updateDisplay();
  }
  lastClk = clk;

  // Debounce the switch and advance the colour once per press.
  const bool button = digitalRead(4);
  if (button != rawButton) {
    rawButton = button;
    buttonChangedAt = millis();
  }

  if (stableButton != rawButton && millis() - buttonChangedAt >= 30) {
    stableButton = rawButton;
    if (stableButton == LOW && supply != Supply::Unavailable) {
      colour = (colour + 1) % 4;
      updateRing();
    }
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

  Serial.print(" | Ring: ");
  const char* names[] = {"off", "red", "green", "blue"};
  Serial.println(supply == Supply::Unavailable ? "inactive" : names[colour]);
}

void setup() {
  Serial.begin(115200);  // Start immediately even without a serial monitor.
  digitalWrite(PIN_USB_HOST_ENABLE, HIGH);
  pinMode(PIN_USB_HOST_ENABLE, OUTPUT);
  pinMode(ringDataPin, INPUT);  // Keep DIN undriven until 5 V is available.

  pinMode(2, INPUT_PULLUP);
  pinMode(3, INPUT_PULLUP);
  pinMode(4, INPUT_PULLUP);
  lastClk = digitalRead(2);

  Wire.begin();
  supply = startPower();
  if (supply != Supply::Unavailable) {
    Serial1.begin(9600);
    ring.begin();
    ring.setBrightness(ringBrightness);
    updateRing();
  }
  shtFound = sht.begin(&Wire);
  sgp.begin(Wire);
  sgpFound = responds(0x59);

  const uint8_t oledAddress =
    responds(0x3C) ? 0x3C : (responds(0x3D) ? 0x3D : 0);

  oledFound = oledAddress != 0 &&
              oled.begin(SSD1306_SWITCHCAPVCC, oledAddress);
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

  // Keep the gas index algorithm on a one-second sampling schedule.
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
    report();
    updateDisplay();
  }
}
