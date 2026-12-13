// KitchenAirBalance_IntegrationTest_USB.ino
// Board: Arduino MKR WiFi 1010. Serial Monitor: 115200 baud.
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

Adafruit_SHT4x sht;
SensirionI2CSgp41 sgp;
VOCGasIndexAlgorithm vocAlgorithm;
NOxGasIndexAlgorithm noxAlgorithm;
Adafruit_SSD1306 oled(128, 64, &Wire, -1);
Adafruit_NeoPixel ring(24, 6, NEO_GRBW + NEO_KHZ800);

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

bool responds(uint8_t address) {
  Wire.beginTransmission(address);
  return Wire.endTransmission() == 0;
}

void updateRing() {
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
    if (pmFresh()) {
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
  oled.println("Turn: change page");
  oled.println("Press: change colour");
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
    if (stableButton == LOW) {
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
    Serial.print(voc); Serial.print('/'); Serial.print(nox);
  } else {
    Serial.print("warming up");
  }

  Serial.print(" | Ring: ");
  const char* names[] = {"off", "red", "green", "blue"};
  Serial.println(names[colour]);
}

void setup() {
  Serial.begin(115200);
  Serial1.begin(9600);

  pinMode(2, INPUT_PULLUP);
  pinMode(3, INPUT_PULLUP);
  pinMode(4, INPUT_PULLUP);
  lastClk = digitalRead(2);

  // Light the ring before initializing I2C to isolate the startup LED test.
  ring.begin();
  ring.setBrightness(16);
  updateRing();

  Wire.begin();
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
}

void loop() {
  readParticles();
  checkControls();

  // Keep the gas index algorithm on a one-second sampling schedule.
  const uint32_t now = millis();
  if ((int32_t)(now - nextSample) >= 0) {
    nextSample += 1000;
    if ((int32_t)(now - nextSample) >= 0) nextSample = now + 1000;

    sampleSensors();
    readParticles();
    report();
    updateDisplay();
  }
}
