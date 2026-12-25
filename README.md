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

### 4.1 Cooking Experiment

The following video demonstrates Kitchen AirBalance operating during a cooking experiment in my studio apartment, showing its real-time response to changes in indoor air quality.

**[▶ Watch the Cooking Experiment Video](https://github.com/user-attachments/assets/759dc840-492b-4bb4-bd04-ee1c244290cd)**

### 4.2 Experimental Results

During everyday use, PM2.5 readings generally ranged from **1 to 15 µg/m³**. After cooking on an electric hob, the mean PM2.5 reading was **1,019.38 µg/m³** across 37 consecutive samples.

<p align="center">
  <img src="./data/figure-2-cooking.png" width="600" alt="PM2.5 concentration and VOC Index after cooking">
</p>

<p align="center">
  <em>Changes in PM2.5 concentration and VOC Index after cooking.</em>
</p>

During vinegar exposure, the VOC Index increased from approximately **100 to 480–495**, while PM2.5 remained between **8 and 11 µg/m³**.

The different responses observed across these experiments support the combined use of PM2.5 and the VOC Index for ventilation decisions.

### 4.3 Power Consumption and Battery Life

During normal monitoring, the sensors and OLED remained active with the LED ring off. Battery current measurements over five cycles produced a time-weighted mean current of approximately **226.24 mA**.

With a **3.7 V, 1,200 mAh LiPo battery**, the estimated average power consumption was **0.84 W**, corresponding to a theoretical battery life of **5.30 hours** under normal monitoring conditions.

[View experimental data and battery life calculations →](./data/)

## 5. Getting Started

1. Review the [component connections and circuit tests](./circuit-testing/).
2. Fabricate the enclosure using the [3D printing and laser cutting files](./modeling/).
3. Follow the [assembly and software installation instructions](./system-integration-and-assembly/).
4. Upload [KitchenAirBalance.ino](./system-integration-and-assembly/KitchenAirBalance.ino) to the Arduino MKR WiFi 1010.

## AI Declaration

ChatGPT and Claude were used to assist with programming, 3D modelling, documentation and visual content creation.
