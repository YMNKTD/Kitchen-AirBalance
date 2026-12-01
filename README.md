# Kitchen AirBalance

**Kitchen AirBalance** is a smart indoor air quality monitoring and ventilation decision-support system designed for people living in studio apartments, where cooking, studying, and sleeping often take place in the same space.

The project was inspired by my personal experience of living in a studio in London. Cooking generates unwanted odours, airborne particles, and excess heat, affecting the environment where I work and rest. While opening a window improves ventilation, it can also cause uncomfortable temperature drops and unnecessary heat loss, particularly during winter.

Built around an **Arduino MKR WiFi 1010**, the system integrates three environmental sensors. The **PMS5003** measures PM1.0, PM2.5, and PM10 concentrations (µg/m³) to monitor airborne particulate pollution. The **SHT41** measures temperature (°C) and relative humidity (%RH) to assess indoor thermal conditions. The **SGP41** provides VOC and NOx indices (1–500) through an adaptive algorithm, indicating changes in gaseous pollution relative to learned environmental baselines.

The system also incorporates an **OLED display**, an **RGB NeoPixel LED ring**, and a **rotary encoder with a push button**. The display presents real-time environmental readings and ventilation recommendations, while the LED ring provides intuitive, colour-coded visual feedback. The rotary encoder enables users to navigate the interface and interact with the system.

By combining environmental monitoring, data analysis, and interactive feedback, Kitchen AirBalance helps users determine **when to open windows, how long to continue ventilating, and when to close windows to minimise unnecessary heat loss**.

Rather than simply monitoring air quality, Kitchen AirBalance aims to balance **indoor air quality, thermal comfort, and energy efficiency**. Although inspired by winter conditions, the system is designed to support healthier and more comfortable studio living throughout the year.
