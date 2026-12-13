# Sensor Testing and Experimental Data

This folder documents the experimental data collected during the development of **Kitchen AirBalance**. The experiments investigated sensor responsiveness, measurement stability and environmental changes in a studio apartment.

The results informed the selection of environmental indicators and the development of the ventilation decision-making algorithm.

## 1. Selection of Environmental Indicators

Seven environmental parameters were evaluated during development. Five were retained for the OLED interface, with three directly contributing to ventilation decisions.

| Parameter | Sensor | OLED Display | Decision Making | Design Rationale |
|---|---|:---:|:---:|---|
| PM2.5 | PMS5003 | Yes | Yes | Demonstrated a substantial response to cooking-related particulate emissions. |
| VOC Index | SGP41 | Yes | Yes | Detected changes in gaseous pollution independently of particulate matter. |
| Temperature | SHT41 | Yes | Yes | Helps maintain thermal comfort and minimise unnecessary heat loss during ventilation. |
| PM10 | PMS5003 | Yes | No | Showed similar overall trends to PM2.5 and was retained for supplementary information. |
| Relative humidity | SHT41 | Yes | No | Provides additional environmental information but showed limited relevance to ventilation decisions under the tested conditions. |
| PM1.0 | PMS5003 | No | No | Provided overlapping information with other particulate matter measurements. |
| NOx Index | SGP41 | No | No | Remained at 1 throughout the recorded integrated tests, showing limited variation. |

The final algorithm combines **PM2.5 concentration, VOC Index and temperature** to balance indoor air quality, thermal comfort and energy efficiency.

## 2. Experimental Results

### 2.1 Perfume Spray Test

Perfume was sprayed into the surrounding air to investigate the responsiveness of the PMS5003 to airborne aerosols.

![PM2.5 response to perfume spray](./figure-1-perfume.png)

*Figure 1. PM2.5 concentration following perfume spray exposure.*

PM2.5 increased from **2 to 54 µg/m³**, reaching 27 times its initial concentration. This demonstrates the sensor's responsiveness to airborne aerosols and highlights the influence of liquid droplets on optical particulate matter measurements.

The horizontal axis represents consecutive samples because timestamps were unavailable.

[View original Serial Monitor data](./PMS5003_test.png)

### 2.2 Air Quality After Cooking

Cooking was conducted using an electric hob in my studio apartment, where the kitchen, living and sleeping areas share the same indoor environment.

![PM2.5 and VOC Index after cooking](./figure-2-cooking.png)

*Figure 2. Changes in PM2.5 concentration and VOC Index after cooking.*

| Measurement | Recorded value |
|---|---:|
| PM2.5 before cooking | 2 µg/m³ |
| Maximum recorded PM2.5 | 1,073 µg/m³ |
| Maximum recorded increase | 1,071 µg/m³ |
| Peak-to-baseline ratio | 536.5× |

Following cooking, PM2.5 peaked at 1,073 µg/m³ before decreasing to 1,007 µg/m³. During the same interval from the first peak to the final reading, the VOC Index continued to increase from 313 to 325.

This difference demonstrates the importance of monitoring both indicators when assessing air quality recovery.

[Before cooking](./PMS5003_test.png) · [After cooking](./system_test_after_cooking.png)

### 2.3 Vinegar Exposure Test

Household vinegar was used to investigate the response of the SGP41 to volatile compounds.

![PM2.5 and VOC Index during vinegar exposure](./figure-3-vinegar.png)

*Figure 3. Changes in PM2.5 concentration and VOC Index during vinegar exposure.*

The VOC Index increased from **480 to 495**, approaching the upper end of its scale, while PM2.5 remained between **8 and 11 µg/m³**.

This experiment demonstrated the complementary behaviour of the two sensors. Monitoring particulate matter alone could overlook significant changes in gaseous indoor conditions.

[View original Serial Monitor data](./SGP41_data_with_vinegar.png)

## 3. Additional Observations

The following tests provided further information about sensor stability and environmental conditions during everyday occupancy.

| Test | Recorded Measurements | Source |
|---|---|---|
| Morning after overnight occupancy with the window closed | PM2.5 13–17 µg/m³, VOC Index 203–204, temperature 21.8 °C | [View data](./system_test_morning_just_woke_up.png) |
| SGP41 initial test | VOC Index 97, NOx Index 7 | [View data](./SGP41_test_initial.png) |
| SHT41 stability test | Temperature 22.87–22.97 °C, relative humidity 47.73–47.82% | [View data](./SHT_41_test.png) |

The morning measurements showed an elevated VOC Index alongside comparatively low particulate matter concentrations, providing further support for the combined use of both air quality indicators.

## 4. Limitations and Future Testing

The experiments were conducted in a residential environment during prototype development. Several limitations should be considered when interpreting the results.

- Sensor measurements were not independently calibrated against reference instruments.
- Exceptionally high particulate matter readings should be interpreted cautiously.
- The VOC Index is a dimensionless measurement relative to an adaptive environmental baseline.
- Figures 2 and 3 represent selected measurement periods, with elapsed time starting from the first complete reading in each screenshot.

Future testing could incorporate continuous data logging, repeated cooking experiments and controlled ventilation periods to quantify air recovery time, temperature reduction and potential energy savings.
