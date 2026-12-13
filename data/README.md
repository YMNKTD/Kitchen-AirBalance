# Sensor Testing and Experimental Data

This folder documents the experimental data collected during the development of **Kitchen AirBalance**. The experiments investigated sensor responsiveness, measurement stability and environmental changes in a studio apartment.

The results informed the selection of environmental indicators and the development of the ventilation decision-making algorithm.

## 1. Selection of Environmental Indicators

Seven environmental parameters were evaluated during development. Five were retained for the OLED interface, with three directly contributing to ventilation decisions.

| Parameter | Sensor | OLED Display | Decision Making | Design Rationale |
|---|---|:---:|:---:|---|
| **PM2.5** | PMS5003 | Yes | Yes | Demonstrated a substantial response to cooking-related particulate emissions. |
| **VOC Index** | SGP41 | Yes | Yes | Detected changes in gaseous conditions independently of particulate matter. |
| **Temperature** | SHT41 | Yes | Yes | Helps assess thermal comfort and determine when to close the window during ventilation. |
| **PM10** | PMS5003 | Yes | No | Showed similar overall trends to PM2.5 and was retained for supplementary information. |
| **Relative humidity** | SHT41 | Yes | No | Provides additional environmental information but showed limited relevance to ventilation decisions under the tested conditions. |
| **PM1.0** | PMS5003 | No | No | Provided overlapping information with other particulate matter measurements. |
| **NOx Index** | SGP41 | No | No | Remained at 1 throughout the recorded integrated tests, showing limited variation. |

The final algorithm combines **PM2.5 concentration, VOC Index and temperature** to balance indoor air quality and thermal comfort.

## 2. Experimental Results

The numerical data used to generate Figures 1–3 are available in CSV format to support independent analysis and reproducibility. Measurements were transcribed from the original Serial Monitor screenshots. Missing values indicate parameters that were not recorded during the corresponding experiment.

**[Download experimental dataset (CSV)](./figure-data.csv)**

### 2.1 Normal Indoor Conditions

Reference measurements were collected in my studio apartment under normal indoor conditions to establish a baseline for comparison with other experimental scenarios.

A total of 40 consecutive measurements were recorded at one-second intervals.

| Parameter | Minimum | Maximum | Mean |
|---|---:|---:|---:|
| PM2.5 (µg/m³) | 3 | 5 | 3.83 |
| VOC Index | 101 | 104 | 102.08 |
| Temperature (°C) | 26.4 | 26.5 | 26.40 |

The measurements remained relatively stable throughout the observation period, and no ventilation or temperature alerts were triggered.

[View original Serial Monitor data](./normal_environment.png)

### 2.2 Aerosol Spray Test

A small amount of liquid spray was introduced into the surrounding air to investigate the responsiveness of the PMS5003 to airborne aerosols.

<p align="center">
  <img src="./figure-1-aerosol-spray.png" width="650" alt="PM2.5 response to aerosol spray">
</p>

<p align="center">
  <em>Figure 1. PM2.5 concentration during the aerosol spray test.</em>
</p>

PM2.5 increased from **2 to 54 µg/m³**, reaching 27 times its initial concentration.

The experiment demonstrated the sensor's responsiveness to airborne aerosols and highlighted the influence of liquid droplets on optical particulate matter measurements.

The horizontal axis represents consecutive samples because timestamps were unavailable.

[View original Serial Monitor data](./PMS5003_test.png)

### 2.3 Air Quality After Cooking

Cooking was conducted using an electric hob in my studio apartment, where the kitchen, living and sleeping areas share the same indoor environment.

<p align="center">
  <img src="./figure-2-cooking.png" width="650" alt="PM2.5 and VOC Index after cooking">
</p>

<p align="center">
  <em>Figure 2. Changes in PM2.5 concentration and VOC Index after cooking.</em>
</p>

| Measurement | Recorded Value |
|---|---:|
| Mean PM2.5 under normal conditions | 3.83 µg/m³ |
| Mean PM2.5 after cooking | 1,019.38 µg/m³ |
| Maximum recorded PM2.5 | 1,073 µg/m³ |
| Ratio of mean concentrations | Approximately 266.5× |

The mean PM2.5 concentration recorded after cooking was approximately **266.5 times** the mean concentration recorded under normal indoor conditions.

During the post-cooking observation period, PM2.5 peaked at 1,073 µg/m³ before decreasing to 1,007 µg/m³. During the same interval from the first peak to the final reading, the VOC Index continued to increase from 313 to 325.

The two indicators therefore exhibited different short-term trends. This observation informed the decision to require both PM2.5 and the VOC Index to satisfy their respective recovery conditions before confirming air quality recovery.

[Normal indoor conditions](./normal_environment.png) · [After cooking](./system_test_after_cooking.png)

### 2.4 Vinegar Exposure Test

Household vinegar was used to investigate the response of the SGP41 to volatile compounds.

<p align="center">
  <img src="./figure-3-vinegar.png" width="650" alt="PM2.5 and VOC Index during vinegar exposure">
</p>

<p align="center">
  <em>Figure 3. Changes in PM2.5 concentration and VOC Index during vinegar exposure.</em>
</p>

The VOC Index increased from **480 to 495**, approaching the upper end of its scale, while PM2.5 remained between **8 and 11 µg/m³**.

This experiment demonstrated the complementary behaviour of the two sensors. Monitoring particulate matter alone could overlook significant changes in gaseous indoor conditions.

[View original Serial Monitor data](./SGP41_data_with_vinegar.png)

## 3. Comparison of Environmental Conditions

The following table summarises the three primary environmental indicators across four indoor scenarios.

| Environmental Condition | PM2.5 (µg/m³) | VOC Index | Temperature (°C) | Source |
|---|---:|---:|---:|---|
| **Normal indoor conditions** | 3–5 | 101–104 | 26.4–26.5 | [View data](./normal_environment.png) |
| **Morning after overnight occupancy** | 13–17 | 203–204 | 21.8 | [View data](./system_test_morning_just_woke_up.png) |
| **After cooking** | 978–1,073 | 300–325 | 24.3–24.4 | [View data](./system_test_after_cooking.png) |
| **Vinegar exposure** | 8–11 | 480–495 | 25.9 | [View data](./SGP41_data_with_vinegar.png) |

*Table 1. Observed ranges of the three primary environmental indicators across different experimental scenarios.*

Cooking produced the highest recorded particulate matter concentrations, while vinegar exposure produced the highest VOC Index.

The morning measurements, collected after sleeping with the window closed, also showed an elevated VOC Index alongside comparatively low particulate matter concentrations.

These observations support the combined use of PM2.5 and the VOC Index for ventilation decisions, with temperature providing additional information about thermal comfort.

## 4. Additional Sensor Testing

Individual sensor tests were conducted before system integration to examine communication and short-term measurement stability.

| Test | Recorded Measurements | Source |
|---|---|---|
| **SGP41 initial test** | VOC Index 97, NOx Index 7 | [View data](./SGP41_test_initial.png) |
| **SHT41 stability test** | Temperature 22.87–22.97 °C, relative humidity 47.73–47.82% | [View data](./SHT_41_test.png) |

## 5. Limitations and Future Testing

The experiments were conducted in a residential environment during prototype development. Several limitations should be considered when interpreting the results.

- Sensor measurements were not independently calibrated against reference instruments.
- Exceptionally high particulate matter readings should be interpreted cautiously.
- Normal indoor and post-cooking measurements were collected during separate observation periods.
- Mean concentrations were calculated using 40 normal indoor readings and 37 post-cooking readings. The concentration ratio was calculated before rounding.
- The VOC Index is a dimensionless measurement relative to an adaptive environmental baseline.
- Figures 2 and 3 represent selected measurement periods, with elapsed time starting from the first complete reading in each screenshot.
- Some original screenshots were captured during earlier development stages and include diagnostic parameters excluded from the final software.
- The ventilation thresholds are prototype design parameters and have not been validated as health-based exposure limits.

Future testing could incorporate continuous data logging, repeated cooking experiments and controlled ventilation periods to quantify air quality recovery time, assess changes in indoor temperature and evaluate the effectiveness of the ventilation recommendations.
