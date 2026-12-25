# Circuit Testing

This folder documents the breadboard integration and power supply testing of **Kitchen AirBalance** before final assembly.

Two Arduino sketches were developed to evaluate sensor communication, user interaction and system operation under both USB and battery power.

## 1. Circuit Configuration

The prototype was built around an Arduino MKR WiFi 1010, integrating three environmental sensors, an OLED display, a rotary encoder and a 24-pixel RGBW NeoPixel ring.

The following tables document the electrical connections used during integration testing.

### 1.1 Environmental Sensors

| Component | Component Pin | MKR WiFi 1010 Pin | Function |
|---|---|---|---|
| **PMS5003 (Pimoroni)** | 5V | 5V | Power supply |
| | GND | GND | Ground |
| | RX | D13 (RX) | UART communication |
| **SHT41** | VIN | 3V3 | Power supply |
| | GND | GND | Ground |
| | SDA | D11 (SDA) | I²C data |
| | SCL | D12 (SCL) | I²C clock |
| **SGP41** | VIN | 3V3 | Power supply |
| | GND | GND | Ground |
| | SDA | D11 (SDA) | I²C data |
| | SCL | D12 (SCL) | I²C clock |

### 1.2 Display and User Interaction

| Component | Component Pin | MKR WiFi 1010 Pin | Function |
|---|---|---|---|
| **OLED SSD1306** | VCC | 3V3 | Power supply |
| | GND | GND | Ground |
| | SDA | D11 (SDA) | I²C data |
| | SCL | D12 (SCL) | I²C clock |
| **Rotary encoder** | + | 3V3 | Power supply |
| | GND | GND | Ground |
| | CLK | D2 | Rotary signal A |
| | DT | D3 | Rotary signal B |
| | SW | D4 | Push button |
| **NeoPixel ring** | PWR | 5V | Power supply |
| | GND | GND | Ground |
| | DIN | D6 | LED control via series resistors |

### 1.3 Power Supply

| Component | Component Terminal | MKR WiFi 1010 Connection | Function |
|---|---|---|---|
| **LiPo battery** | Positive (+) | Battery connector (+) via switch | 3.7 V power input |
| | Negative (−) | Battery connector (−) | Ground |
| **USB cable** | Micro-USB | USB port | Power supply and programming |

### 1.4 Wiring Notes

- All components share a common ground.
- The PMS5003 and NeoPixel ring are powered through the 5V pin.
- The SHT41, SGP41, OLED display and rotary encoder are powered through the 3V3 (VCC) pin.
- The SHT41, SGP41 and OLED display share the same I²C bus.
- The PMS5003 uses the RX-labelled pin on the Pimoroni breakout, connected to D13 (RX) at 9600 baud.
- Series resistors are placed between D6 and the NeoPixel data input to reduce signal transients.
- The onboard PMIC provides the boosted 5 V supply during battery operation.

## 2. Power Supply Testing

### 2.1 USB Power

The initial integration test used USB power to evaluate sensor communication, OLED operation, rotary encoder input and LED ring functionality.

Environmental measurements and diagnostic information were monitored through the Arduino Serial Monitor at 115200 baud.

<p align="center">
  <img src="./overall_circuit_test_USB_powered_bb.png" width="700" alt="USB-powered breadboard circuit diagram">
</p>

<p align="center">
  <em>Figure 1. USB-powered breadboard circuit diagram.</em>
</p>

**Test code:** [KitchenAirBalance_IntegrationTest_USB.ino](./KitchenAirBalance_IntegrationTest_USB.ino)

### 2.2 LiPo Battery Power

A 3.7 V, 1200 mAh LiPo battery was connected to the dedicated battery connector on the MKR WiFi 1010.

To supply the PMS5003 and NeoPixel ring with 5 V, the battery-powered sketch activates the onboard Power Management Integrated Circuit (PMIC) in USB OTG boost mode, eliminating the need for an external boost converter in this prototype.

<p align="center">
  <img src="./overall_circuit_test_battery_powered_bb.png" width="700" alt="LiPo-powered breadboard circuit diagram">
</p>

<p align="center">
  <em>Figure 2. LiPo-powered breadboard circuit diagram with an integrated power switch.</em>
</p>

**Test code:** [KitchenAirBalance_IntegrationTest_Battery.ino](./KitchenAirBalance_IntegrationTest_Battery.ino)

The battery-powered sketch incorporates automatic boost activation, a startup retry mechanism and continuous PMIC status monitoring. If the required power state becomes unavailable, PMS5003 communication and LED control are suspended.

## 3. Prototype Testing and Voltage Verification

The integrated prototype was tested under both power supply configurations. A digital multimeter was used to independently verify the boosted output voltage during battery operation.

<table align="center">
  <tr>
    <td align="center" width="33%">
      <img src="./usb-powered-system-test.jpg" width="240" alt="USB-powered prototype">
    </td>
    <td align="center" width="33%">
      <img src="./lipo-powered-system-test.jpg" width="240" alt="LiPo-powered prototype">
    </td>
    <td align="center" width="33%">
      <img src="./boost-output-voltage.jpg" width="240" alt="Multimeter displaying 5.10 V">
    </td>
  </tr>
  <tr>
    <td align="center"><em>(a) USB-powered prototype</em></td>
    <td align="center"><em>(b) LiPo-powered prototype</em></td>
    <td align="center"><em>(c) Boost output voltage</em></td>
  </tr>
</table>

<p align="center">
  <em>Figure 3. Physical prototype testing and voltage verification.</em>
</p>

| Parameter | Specification / Result |
|---|---|
| Battery type | Single-cell LiPo |
| Battery capacity | 1200 mAh |
| Nominal battery voltage | 3.7 V |
| Boost method | Onboard PMIC (USB OTG) |
| Target output voltage | 5.00 V |
| Measured output voltage | **5.10 V** |
| Deviation from target | +2.0% |

The measured output voltage was 2% above the nominal 5 V target. The battery-powered prototype successfully displayed particulate matter readings on the OLED while the LED ring was illuminated, demonstrating standalone operation.

## 4. Functional Testing

Both sketches were designed to evaluate the following hardware functions.

| Function | Test Description |
|---|---|
| Particulate sensing | Read PM1.0, PM2.5 and PM10 through UART with checksum validation. |
| Gas sensing | Calculate VOC and NOx indices using the Sensirion Gas Index Algorithm. |
| Temperature and humidity | Collect environmental measurements and provide compensation for the SGP41. |
| OLED display | Display particulate matter, gas indices and indoor comfort measurements across three pages. |
| Rotary encoder | Rotate to navigate between pages and press to change the LED colour. |
| NeoPixel ring | Cycle through red, green, blue and off states. |

The LED colours were controlled manually during integration testing to verify hardware functionality independently of the final ventilation algorithm.

## 5. Test Outcome

The prototype demonstrated operation under both USB and LiPo battery power. The measured boost output of **5.10 V** supported the use of the onboard PMIC for standalone operation without additional voltage conversion hardware.

Battery current measurements and estimated operating time are available in [Sensor Testing and Experimental Data](../data/). Further testing is required to verify actual battery life and power conversion efficiency.
