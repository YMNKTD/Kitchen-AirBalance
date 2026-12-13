# System Integration and Assembly

This folder documents the final electrical integration, physical assembly and embedded software of **Kitchen AirBalance**, combining environmental sensing, ventilation recommendations and interactive visual feedback within a custom-designed enclosure.

## 1. Final Circuit Design

The system is built around an Arduino MKR WiFi 1010, integrating the PMS5003, SHT41, SGP41, SSD1306 OLED display, rotary encoder and 24-pixel RGBW NeoPixel ring.

A 3.7 V, 1200 mAh LiPo battery provides portable power through a dedicated power switch. The onboard Power Management Integrated Circuit (PMIC) supports voltage boosting for the 5 V components during battery operation.

Two 220 Ω resistors are connected in series between digital pin D6 and the NeoPixel ring's data input (DIN), providing a total resistance of **440 Ω** to reduce signal ringing and voltage transients.

### 1.1 Circuit Schematic

<p align="center">
  <img src="./Kitchen_AirBalance_Schematic.png" width="750" alt="Kitchen AirBalance circuit schematic">
</p>

<p align="center">
  <em>Figure 1. Electrical schematic of the complete system.</em>
</p>

### 1.2 Wiring Diagram

<p align="center">
  <img src="./overall_circuit.png" width="700" alt="Kitchen AirBalance wiring diagram">
</p>

<p align="center">
  <em>Figure 2. Final breadboard wiring and component connections.</em>
</p>

Detailed pin assignments, component connections and power supply verification are available in [Circuit Testing](../circuit-testing/).

## 2. Physical Assembly

The electronic components were integrated into a custom 3D-printed PLA enclosure with laser-cut acrylic inserts.

<p align="center">
  <img src="./internal_circuit_routing.jpg" height="300" alt="Internal circuit routing">
  &nbsp;&nbsp;
  <img src="./product_appearance.jpg" height="300" alt="Assembled Kitchen AirBalance">
</p>

<p align="center">
  <em>Figure 3. Internal component arrangement (left) and assembled prototype (right).</em>
</p>

### 2.1 Assembly Procedure

1. Install the OLED display and NeoPixel ring behind the front panel.
2. Fit the 5 mm transparent acrylic screen and 3 mm translucent acrylic diffuser.
3. Mount the rotary encoder and power switch into their corresponding openings.
4. Position the Arduino, breadboard, battery and environmental sensors inside the enclosure.
5. Route the jumper wires while keeping sensor openings, airflow paths and moving components unobstructed.
6. Verify electrical connections and system operation before fitting the enclosure cover.

The transparent acrylic protects the OLED display, while the translucent acrylic distributes light from the NeoPixel ring.

Enclosure dimensions, manufacturing files, printing tolerances and laser-cutting details are available in [Modelling and Fabrication](../modeling/).

## 3. Embedded Software

**[KitchenAirBalance.ino](./KitchenAirBalance.ino)**

The final program integrates sensor acquisition, power management, environmental assessment, OLED visualisation and LED feedback. The system operates locally without requiring Wi-Fi or an external server.

| Configuration | Specification |
|---|---|
| **Microcontroller** | Arduino MKR WiFi 1010 |
| **Development environment** | Arduino IDE |
| **Serial Monitor** | 115200 baud |
| **Sensor sampling interval** | 1 second |
| **Display page interval** | 3 seconds |
| **Default comfort range** | 21–30 °C |
| **Power supply** | USB or 3.7 V LiPo battery |
| **Voltage boosting** | Onboard PMIC (USB OTG) |

### 3.1 Ventilation Decision Logic

The system uses PM2.5 concentration, VOC Index and indoor temperature to generate ventilation recommendations. PM10 and relative humidity are displayed as supplementary information.

| System State | Trigger Condition | LED Feedback |
|---|---|---|
| **Startup** | First 5 seconds | Rotating rainbow |
| **Normal monitoring** | No active alerts or settings | Off |
| **Open window** | PM2.5 > 250 µg/m³ or VOC Index > 320 | Flashing red ring |
| **Air recovery** | Air quality alert acknowledged | Dynamic teal-to-purple progress indicator |
| **Air recovered** | PM2.5 < 180 µg/m³ and VOC Index < 200 following an alert | Green ring |
| **Close window** | Temperature more than 2 °C outside the configured comfort range | Yellow ring or yellow progress indicator |
| **Temperature settings** | Comfort range adjustment | Light blue ring |

Different activation and recovery thresholds introduce hysteresis, reducing repeated alerts when measurements fluctuate around a threshold.

The recovery indicator is activated after an air quality alert is acknowledged. It remains visible in yellow when a temperature warning occurs simultaneously. Once both air quality recovery conditions are satisfied, the OLED displays **AIR RECOVERED** and the LED ring turns green.

The thresholds are prototype-specific design parameters informed by experimental observations and require further validation.

### 3.2 Software Flowchart

The following flowchart illustrates the core decision-making process of Kitchen AirBalance, including environmental monitoring, ventilation alerts, air quality recovery and thermal comfort reminders.

<p align="center">
  <img src="./software-flowchart.svg" width="700" alt="Kitchen AirBalance software flowchart">
</p>

<p align="center">
  <em>Figure 4. Core software logic and ventilation decision-making process.</em>
</p>

The system continuously evaluates environmental conditions. An air quality alert is triggered when either PM2.5 or the VOC Index exceeds its activation threshold. Recovery requires both indicators to fall below their respective recovery thresholds.

Temperature is evaluated independently to provide thermal comfort reminders. The software prioritises active air quality warnings, followed by recovery confirmation, recovery progress, temperature reminders and user settings.

### 3.3 User Interaction

The OLED automatically cycles through three information pages.

| Page | Displayed Information |
|---|---|
| **Temperature and Humidity** | Temperature, relative humidity and configured comfort range |
| **Particulate Matter** | PM2.5 and PM10 concentrations |
| **Gas Index** | VOC Index |

The rotary encoder allows users to personalise their thermal comfort preferences and acknowledge notifications directly on the device.

| User Action | System Response |
|---|---|
| Rotate the knob during normal monitoring | Adjust the minimum comfort temperature |
| Leave the knob idle for 3 seconds | Confirm the minimum and proceed to the maximum temperature |
| Rotate the knob again | Adjust the maximum comfort temperature |
| Leave the knob idle for 3 seconds | Confirm settings and return to monitoring |
| Rotate the knob during an alert | Acknowledge or dismiss the notification |

### 3.4 Power Management

The embedded software automatically detects external power and requests onboard voltage boosting during battery operation.

The power management mechanism incorporates:

- Automatic PMIC boost activation.
- Startup retry following unsuccessful boost activation.
- Continuous power status monitoring.
- PMIC watchdog maintenance.
- Suspension of PMS5003 communication and LED control if the required power state becomes unavailable.

The LED ring remains off during normal monitoring to reduce unnecessary power consumption.

## 4. Software Installation

### 4.1 Required Libraries

Install the following libraries through the Arduino IDE Library Manager.

- Adafruit SHT4x
- Adafruit Unified Sensor
- Adafruit BusIO
- Adafruit SSD1306
- Adafruit GFX Library
- Adafruit NeoPixel
- Sensirion I2C SGP41
- Sensirion Gas Index Algorithm

### 4.2 Uploading the Program

1. Download [KitchenAirBalance.ino](./KitchenAirBalance.ino).
2. Open the sketch in the Arduino IDE.
3. Install the Arduino SAMD Boards package and required libraries.
4. Select **Arduino MKR WiFi 1010** and the corresponding serial port.
5. Upload the sketch through USB.
6. Verify the startup animation, sensor readings and rotary encoder operation.

For standalone battery operation, disconnect USB before enabling the LiPo battery supply. Switch off battery power before reconnecting USB.
