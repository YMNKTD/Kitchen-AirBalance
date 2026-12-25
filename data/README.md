# Sensor Testing and Experimental Data

This folder documents the sensor tests, environmental observations and battery current measurements conducted during the development of **Kitchen AirBalance**.

## 1. Selection of Environmental Indicators

Seven environmental parameters were evaluated during development. Five were retained for the OLED interface, with three directly contributing to ventilation decisions.

| Parameter | Sensor | OLED Display | Decision Making | Design Rationale |
|---|---|:---:|:---:|---|
| **PM2.5** | PMS5003 | Yes | Yes | Detects airborne particles generated during cooking. |
| **VOC Index** | SGP41 | Yes | Yes | Detects changes in gaseous conditions when PM2.5 remains low. |
| **Temperature** | SHT41 | Yes | Yes | Supports personalised ventilation reminders and thermal comfort. |
| **PM10** | PMS5003 | Yes | No | Showed similar trends to PM2.5. |
| **Relative humidity** | SHT41 | Yes | No | Provides additional information and supports SGP41 humidity compensation. |
| **PM1.0** | PMS5003 | No | No | Provided overlapping information with PM2.5. |
| **NOx Index** | SGP41 | No | No | Showed little variation during integration testing. |

The final algorithm combines **PM2.5 concentration, VOC Index and temperature** to balance indoor air quality and thermal comfort.

## 2. Experimental Results

The numerical data used to generate Figures 1–3 are available in CSV format. The dataset contains 84 readings transcribed from the original Serial Monitor screenshots.

**[Download experimental dataset (CSV)](./figure-data.csv)**

### 2.1 Normal Indoor Conditions

During everyday use in my studio apartment, PM2.5 readings generally ranged from **1 to 15 µg/m³**.

In a recorded sample of 40 consecutive measurements, PM2.5 remained between 3 and 5 µg/m³, while the VOC Index remained between 101 and 104.

[View original Serial Monitor data](./normal_environment.png)

### 2.2 Aerosol Spray Test

A small amount of liquid spray was introduced into the surrounding air to test the responsiveness of the PMS5003.

<p align="center">
  <img src="./figure-1-aerosol-spray.png" width="650" alt="PM2.5 response to aerosol spray">
</p>

<p align="center">
  <em>Figure 1. PM2.5 concentration during the aerosol spray test.</em>
</p>

PM2.5 readings increased from **2 to 54 µg/m³**, confirming that the sensor responded to airborne aerosols.

The horizontal axis represents consecutive samples because timestamps were unavailable.

[View original Serial Monitor data](./PMS5003_test.png)

### 2.3 Air Quality After Cooking

Cooking was conducted using an electric hob in my studio apartment.

<p align="center">
  <img src="./figure-2-cooking.png" width="650" alt="PM2.5 and VOC Index after cooking">
</p>

<p align="center">
  <em>Figure 2. Changes in PM2.5 concentration and VOC Index after cooking.</em>
</p>

| Measurement | Recorded Value |
|---|---:|
| Number of samples | 37 |
| Mean PM2.5 | 1,019.38 µg/m³ |
| Maximum PM2.5 | 1,073 µg/m³ |
| VOC Index range | 300–325 |

All 37 PM2.5 readings exceeded the alert threshold of **250 µg/m³**, while only four VOC Index readings exceeded **320**.

[View original Serial Monitor data](./system_test_after_cooking.png)

### 2.4 Vinegar Exposure Test

Household vinegar was used to investigate the response of the SGP41 to volatile compounds.

<p align="center">
  <img src="./figure-3-vinegar.png" width="650" alt="PM2.5 and VOC Index during vinegar exposure">
</p>

<p align="center">
  <em>Figure 3. Changes in PM2.5 concentration and VOC Index during vinegar exposure.</em>
</p>

The VOC Index increased from approximately **100** before exposure to **480–495** after vinegar was placed near the sensor. Figure 3 shows the readings recorded after this initial increase.

All 40 VOC Index readings exceeded **320**, while PM2.5 remained between **8 and 11 µg/m³**, within its usual indoor range.

Monitoring PM2.5 alone would have missed this event.

[View original Serial Monitor data](./SGP41_data_with_vinegar.png)

## 3. Comparison of Environmental Conditions

| Environmental Condition | PM2.5 (µg/m³) | VOC Index | Temperature (°C) | Source |
|---|---:|---:|---:|---|
| **Normal indoor sample** | 3–5 | 101–104 | 26.4–26.5 | [View data](./normal_environment.png) |
| **Morning after overnight occupancy** | 13–17 | 203–204 | 21.8 | [View data](./system_test_morning_just_woke_up.png) |
| **After cooking** | 978–1,073 | 300–325 | 24.3–24.4 | [View data](./system_test_after_cooking.png) |
| **Vinegar exposure** | 8–11 | 480–495 | 25.9 | [View data](./SGP41_data_with_vinegar.png) |

*Table 1. Recorded ranges of the three primary environmental indicators across four observation periods.*

Cooking produced the highest recorded PM2.5 readings, while vinegar exposure produced the highest VOC Index.

These observations support the combined use of PM2.5 and the VOC Index for ventilation decisions, with indoor temperature providing additional information about thermal comfort.

## 4. Additional Sensor Testing

| Test | Recorded Result | Source |
|---|---|---|
| **SGP41 initial test** | VOC Index 97, NOx Index 7 | [View data](./SGP41_test_initial.png) |
| **SHT41 stability test** | Temperature 22.87–22.97 °C, relative humidity 47.73–47.82% | [View data](./SHT_41_test.png) |
| **Temperature reminder** | The LED ring turned yellow and the OLED displayed CLOSE WINDOW. | [View image](../images/close_the_window_reminder_uncomfortable_temp.jpg) |

## 5. Power Consumption and Battery Life

### 5.1 Current Measurements

A digital multimeter was connected in series with the **3.7 V, 1,200 mAh LiPo battery**. Measurements were taken during normal monitoring with the USB cable disconnected, the sensors and OLED active, and the LED ring off.

<p align="center">
  <img src="./measuring_current.jpg" width="450" alt="Battery current measurement using a digital multimeter">
</p>

<p align="center">
  <em>Figure 4. Measurement of total system current during battery operation.</em>
</p>

Periodic fluctuations in current consumption were observed across five measurement cycles.

| Cycle | Low Current (mA) | High Current (mA) |
|:---:|---:|---:|
| 1 | 200 | 290 |
| 2 | 210 | 270 |
| 3 | 230 | 290 |
| 4 | 200 | 290 |
| 5 | 200 | 280 |
| **Mean** | **208.00** | **284.00** |

*Table 2. Battery current measurements during normal monitoring.*

The lower and higher current readings lasted approximately **1.9 s** and **0.6 s**, respectively, within each 2.5 s cycle.

### 5.2 Power and Battery Life Calculations

The time-weighted mean current was calculated using the observed duration of each current level.

| Quantity | Calculation | Result |
|---|---|---:|
| Time-weighted mean current | (208 × 1.9 + 284 × 0.6) / 2.5 | **226.24 mA** |
| Average power consumption | 3.7 × 0.22624 | **0.84 W** |
| Nominal battery energy | 3.7 × 1.2 | **4.44 Wh** |
| Theoretical battery life | 1,200 / 226.24 | **5.30 h** |

*Table 3. Estimated power consumption and battery life under normal monitoring conditions.*

The calculations use the nominal battery voltage and rated capacity. Measuring current at the battery accounts for voltage conversion losses.

[View power supply testing and voltage verification](../circuit-testing/)

## 6. Limitations

- Sensor measurements were not independently calibrated against reference instruments.
- Exceptionally high particulate matter readings should be interpreted cautiously.
- The VOC Index represents changes relative to an adaptive environmental baseline.
- The ventilation thresholds are prototype design parameters and have not been validated as health-based exposure limits.
- The multimeter display may have missed brief fluctuations in current consumption.
- The estimated battery life excludes start-up and LED alerts and has not been verified through a full discharge test.
