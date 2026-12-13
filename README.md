# Kitchen AirBalance

<p align="center">
  <img src="./images/kitchen-airbalance-banner.png" width="100%" alt="Kitchen AirBalance">
</p>

<p align="center">
  <strong>Balancing indoor air quality and thermal comfort.</strong>
</p>

---

## 1. Project Overview

**Kitchen AirBalance** is an interactive kitchen air quality monitoring and ventilation guidance system designed for studio apartments.

The project was inspired by my experience of living in a studio apartment in London, where cooking, studying and sleeping take place in the same space. Cooking can generate airborne particles and unwanted odours, while prolonged ventilation during winter can cause uncomfortable temperature drops.

Kitchen AirBalance addresses a simple question: **When should I open the window, and when should I close it?**

By monitoring PM2.5 concentration, VOC Index and indoor temperature, the device provides real-time ventilation recommendations, helping users balance indoor air quality and thermal comfort.

## 2. Physical Prototype

<p align="center">
  <img src="./system-integration-and-assembly/product_appearance.jpg" height="300" alt="Assembled Kitchen AirBalance prototype">
  &nbsp;&nbsp;
  <img src="./system-integration-and-assembly/internal_circuit_routing.jpg" height="300" alt="Internal circuit arrangement">
</p>

<p align="center">
  <em>Assembled prototype and internal circuit arrangement.</em>
</p>

Built around an **Arduino MKR WiFi 1010**, the prototype integrates three environmental sensors, a 0.96-inch OLED display, a 24-pixel RGBW NeoPixel ring and a rotary encoder with a push button.

The custom enclosure combines 3D-printed PLA components with laser-cut acrylic, incorporating a transparent display window and a translucent LED diffuser.

The device supports both USB and rechargeable LiPo battery operation and functions independently without an internet connection.

## 3. How It Works

Three primary environmental indicators inform the ventilation recommendations.

| Indicator | Sensor | Purpose |
|---|---|---|
| PM2.5 (µg/m³) | PMS5003 | Detect cooking-related airborne particles |
| VOC Index | SGP41 | Identify changes in airborne volatile compounds |
| Temperature (°C) | SHT41 | Assess indoor thermal comfort |

Users can adjust their preferred temperature range using the rotary encoder. The OLED display presents environmental readings and recommendations, while the LED ring communicates changes in system status.

<p align="center">
  <img src="./images/open_the_window_warning.jpg" height="250" alt="Open window warning">
  &nbsp;&nbsp;
  <img src="./images/air_recovery_progress_bar.jpg" height="250" alt="Air quality recovery progress">
</p>

<p align="center">
  <em>Open-window warning (left) and air quality recovery progress (right).</em>
</p>

<p align="center">
  <img src="./images/close_the_window_reminder_uncomfortable_temp.jpg" height="250" alt="Close window reminder">
  &nbsp;&nbsp;
  <img src="./images/air_recovered_reminder.jpg" height="250" alt="Air quality recovered">
</p>

<p align="center">
  <em>Temperature-based close-window reminder (left) and air quality recovery confirmation (right).</em>
</p>

| LED Feedback | System Response |
|---|---|
| ⚫ Off | Normal monitoring |
| 🔴 Flashing red | Open the window |
| 🟣 Teal-to-purple progress | Air quality recovery in progress |
| 🟡 Yellow | Close-window reminder for thermal comfort |
| 🟢 Green | Air quality recovery confirmed |

The algorithm uses separate activation and recovery thresholds to reduce repeated alerts caused by fluctuating measurements.

Once an air quality alert is acknowledged, the LED ring displays recovery progress. If the temperature exceeds the configured comfort limits by more than 2 °C, the indicator turns yellow. Both PM2.5 and the VOC Index must satisfy their respective recovery conditions before the green confirmation appears.

## 4. Experimental Evaluation

Seven environmental parameters were evaluated during development. PM2.5, VOC Index and temperature were selected as the primary decision-making indicators based on experimental observations.

During testing in my studio apartment, mean PM2.5 increased from **3.83 µg/m³ under normal conditions to 1,019.38 µg/m³ after cooking**.

<p align="center">
  <img src="./data/figure-2-cooking.png" width="600" alt="PM2.5 concentration and VOC Index after cooking">
</p>

<p align="center">
  <em>Changes in PM2.5 concentration and VOC Index after cooking.</em>
</p>

While PM2.5 decreased from 1,073 to 1,007 µg/m³, the VOC Index continued to rise from 313 to 325. This observation informed the decision to evaluate both indicators when determining air quality recovery.

The current thresholds are prototype design parameters informed by experimental observations. Further testing across different indoor environments is required to assess their wider applicability.

[View experimental data and analysis →](./data/)

## 5. Repository Structure

| Directory | Contents |
|---|---|
| [Circuit Testing](./circuit-testing/) | Component testing, wiring configurations and power supply verification |
| [Modelling and Fabrication](./modeling/) | Enclosure design, component dimensions, STL files and laser cutting |
| [System Integration and Assembly](./system-integration-and-assembly/) | Circuit schematic, physical assembly, Arduino code and installation instructions |
| [Experimental Data](./data/) | Sensor measurements, experimental results and analysis |
| [Images](./images/) | Product photographs and interface demonstrations |

## 6. Getting Started

1. Review the [component connections and circuit tests](./circuit-testing/).
2. Fabricate the enclosure using the [3D printing and laser cutting files](./modeling/).
3. Follow the [assembly and software installation instructions](./system-integration-and-assembly/).
4. Upload [KitchenAirBalance.ino](./system-integration-and-assembly/KitchenAirBalance.ino) to the Arduino MKR WiFi 1010.

## AI Declaration

ChatGPT and Claude were used to assist with programming, 3D modelling, documentation and visual content creation.
