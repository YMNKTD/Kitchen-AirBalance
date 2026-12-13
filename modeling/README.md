# Kitchen AirBalance – Modelling and Fabrication

## 1. Overview

The final Kitchen AirBalance enclosure consists of four FDM-printed PLA parts (body, cover, knob cover and screen cover), a 5 mm clear acrylic screen window and a 3 mm translucent acrylic LED diffuser, accommodating 11 electronic component groups.

The enclosure was designed to accommodate the physical dimensions of the electronic components while providing access to the display, rotary encoder, power switch and sensor openings.

All dimensions are in millimetres (mm), stated as length × width × height unless otherwise specified.

Printed-part dimensions were obtained from the final SolidWorks STEP/STL exports (December 2026). Electronic component dimensions were obtained from physical measurements, manufacturer datasheets and component models.

### 1.1 Measurement Sources

| Source Code | Meaning |
|---|---|
| M | Measured with calipers on the actual component |
| O | Official datasheet or product page |
| R | Industry standard or common value |
| P | Estimated from photographs |
| CAL | Calculated from other measurements |
| TBD | To be confirmed |

Physical measurements take priority over datasheet dimensions where differences exist.

## 2. Electronic Components and Sensors

Overall dimensions exclude cables and wires unless otherwise stated.

| ID | Component | Overall Size (mm) | Key Details | Source |
|---|---|---|---|---|
| C01 | **Arduino MKR WiFi 1010 on breadboard** | 90.69 × 56.73 × 20.83 | Breadboard 82.94 × 56.73 × 9.49. Arduino extends 7.75 beyond the breadboard at the USB end, including a 1.4 USB connector protrusion. Header pins positioned in columns c and i. | M |
| C02 | **Plantower PMS5003** | 50.15 × 21.16 × 38.17 | Four M2 mounting holes with a pitch of 45 × 33. Eight-pin connector and a 10 mm outlet clearance zone. | M, O/TBD |
| C03 | **Pimoroni PMS5003 breakout** | PCB 17.81 × 18.06, 13.1 high with connector | Connector height 3.0. Ribbon cable modelled with a length of 100. | M, CAL, cable P/TBD |
| C04 | **Adafruit SHT41** | PCB 24.95 × 17.52, 4.55 above PCB | Two STEMMA QT connectors. Measured height of 4.55 used instead of the datasheet value of 4.8. | M |
| C05 | **GY-SGP41** | PCB 13.26 × 10.41 | Four pins and a Ø3.2 mounting hole at (9.9, 3.3). | M, hole P/TBD |
| C06 | **0.96-inch OLED SSD1306** | PCB 27.37 × 24.87 | Glass, display area and FPC tail modelled. Four slotted mounting holes. Header spacer 1.61 (CAL) and 2.5 (measured on loose header). | M, CAL, holes P/TBD |
| C07 | **24-pixel RGBW NeoPixel ring** | Ø66.2 OD / Ø52.33 ID × 3.25 | Additional 2 mm rear clearance for solder joints and wiring. | M |
| C08 | **Rotary encoder with knob (KY-040)** | 32.2 × 19.2 × 29.36 | PCB 26 × 19. M7 thread with a length of 7, shaft length 20, knob Ø15 × 16.5, push travel 1.5 and PCB holes Ø3. | O, height M, holes P/TBD |
| C09 | **Round push-button power switch** | Head Ø17.59 × 8.7, total length 23.60 | Hex nut 14.01 across flats × 2.00. Thread modelled as M12 × 1. | M, thread P/TBD |
| C10 | **3.7 V 1200 mAh LiPo battery** | 61.95 × 34.69 × 4.71 | JST-PH lead with a PHR-2 connector measuring 6.85 × 5.80 × 4.50. | M, connector orientation TBD |
| C11 | **Dupont jumper wires and headers** | Header spacer 2.5 high | Dupont housing approximately 14 × 2.54. An 8 mm bend radius was allowed at cable exits. | M, others P |

## 3. 3D-Printed Enclosure

The enclosure consists of four individual PLA parts arranged for printing on a single Bambu Lab H2D build plate.

The dimensions below represent the bounding boxes measured from the final STL files. The listed volumes represent solid model volumes.

### 3.1 Enclosure Dimensions

| Part | Bounding Box (mm) | Solid Volume (cm³) | Design Features | Print Orientation |
|---|---|---:|---|---|
| **Body** | 120 × 170 × 105 | 372.8 | 5 mm side walls. The footprint tapers from 120 at the front to approximately 60 at the back. A 3 mm deep slot with a 2 mm retaining lip accommodates the sliding cover. | Open side up with tree supports |
| **Cover** | 114 × 167 × 5 | 72.1 | Two-step edge with a 2.5 mm lower step and a 2.5 mm upper step. The upper section is 3 mm narrower on each side. | Flat |
| **Knob cover** | 37.54 × 45.97 × 3 | 2.5 | Central opening approximately 21.7 × 27.6. | Flat |
| **Screen cover** | 45.60 × 24.52 × 3 | 2.6 | Flat retaining plate for the OLED assembly. | Flat |

### 3.2 Printing Configuration

| Parameter | Specification |
|---|---|
| **Printer** | Bambu Lab H2D |
| **Manufacturing process** | Fused Deposition Modelling (FDM) |
| **Material** | PLA |
| **Nozzle diameter** | 0.4 mm |
| **Layer height** | 0.2 mm |
| **Model scale** | 100% |
| **Number of printed parts** | 4 |
| **Part spacing** | 10 mm |
| **Build plate layout** | X 53–297 mm, Y 47–273 mm |

### 3.3 3D Printing File

The STL file contains all four enclosure parts arranged for printing on a single build plate.

**[Download the complete H2D print-plate STL](./KAB%20Final%20-%20H2D%20Print%20Plate.stl)**

## 4. Laser Cutting

Two acrylic components were manufactured using laser cutting to protect the OLED display and distribute light from the NeoPixel ring.

### 4.1 Acrylic Components

| Part | Dimensions (mm) | Material | Function | Cutting File |
|---|---|---|---|---|
| **Screen window** | 26 × 19 | 5 mm clear acrylic | Protects the OLED while maintaining visibility. | [Download PDF](./rect_26x19_5mm_acrylic_cut.pdf) |
| **LED ring diffuser** | Ø70 OD / Ø50 ID | 3 mm translucent acrylic | Diffuses light from the NeoPixel ring. | [Download PDF](./ring_OD70_ID50_3mm_acrylic_cut.pdf) |

### 4.2 Assembly and Fit

- Insert the rectangular transparent acrylic panel into the opening in front of the OLED display.
- Position the circular translucent acrylic diffuser above the NeoPixel ring.
- Both acrylic components are designed for a close fit within their corresponding openings.
- With sufficient laser-cutting and 3D-printing accuracy, both components can be installed directly without adhesive.
- If a component fits too tightly, lightly sand its edges or adjust the corresponding opening.

## 5. Manufacturing Tolerances and Clearances

The enclosure was designed with a standard component clearance of 0.20 mm per side to accommodate dimensional variation during FDM printing.

The estimated caliper measurement uncertainty of ±0.02 mm is relatively small compared with the anticipated manufacturing variation.

### 5.1 Manufacturing Tolerances

| Manufacturing Process | Typical Tolerance | Impact on Assembly |
|---|---|---|
| **FDM printing (PLA)** | ±0.1–0.2 mm in X/Y, 0.2 mm layer height | Holes and slots may print slightly undersized. First-layer expansion may affect close-fitting features. |
| **PLA shrinkage** | Approximately 0.2–0.5% | Potential dimensional reduction of approximately 0.3–0.9 mm over the 170 mm body length. |
| **CO₂ laser cutting (5 mm acrylic)** | Approximate kerf of 0.1–0.2 mm | External dimensions may decrease and internal openings may increase by approximately 0.05–0.1 mm per edge without kerf compensation. |

These values represent indicative manufacturing allowances. Individual printer accuracy, material shrinkage and laser kerf were not independently measured.

### 5.2 Design Clearances

The following parameters were incorporated into the component mounting and enclosure design.

| Parameter | Value (mm) | Design Purpose |
|---|---|---|
| **Component clearance per side** | 0.20 | Provides a close fit between components and mounting pockets. |
| **Battery clearance per side** | 0.50 | Accommodates dimensional variation and avoids excessive compression of the battery pouch. |
| **Cable and connector openings** | +0.60 per side | Provides additional space for plugs, USB connections and cable exits. |
| **Snap-fit interference** | 0.25 | Provides mechanical retention through a 0.45 mm snap feature and 0.20 mm clearance. |
| **Component mounting wall thickness** | 1.68 | Equivalent to four extrusion lines of 0.42 mm. |
| **Mounting floor thickness** | 1.20 | Equivalent to six layers of 0.20 mm. |
| **Pin and solder clearance below PCBs** | 1.00 | Accommodates through-hole pins and solder joints. |
| **Power switch mounting hole** | Ø12.4 | Accommodates the nominal M12 thread with 0.20 mm clearance per side. |
| **Encoder shaft hole** | Ø7.6 | Accommodates the M7 threaded shaft. |
| **Encoder mounting** | Ø4.5 hole, 7.3 nut trap | Accommodates M4 mounting hardware. |
| **Maximum wall thickness at the knob** | 2.48 | Preserves sufficient clearance for the encoder's mechanical push travel. |

### 5.3 Cover-to-Body Fit

The sliding cover and enclosure slot share the same nominal dimensions, resulting in a nominal lateral clearance of 0.00 mm per side.

The cover has a length of 167 mm, matching the slot depth. Its 2.5 mm lower step fits within a 3.0 mm slot, providing 0.5 mm of vertical clearance.

Manufacturing variation may affect the sliding fit. If excessive friction occurs, a lateral clearance of 0.20–0.25 mm per side is recommended to improve reproducibility across different printers.

### 5.4 Prototype Validation

The enclosure was successfully manufactured and assembled with the electronic components installed.

The physical prototype demonstrates the feasibility of integrating the sensors, display, controls and power supply within the enclosure. Individual manufacturing tolerances and component clearances have not been independently measured after fabrication.

The power switch thread diameter and rotary encoder PCB mounting hole positions remain approximate design references.

## 6. Printing and Assembly Recommendations

- Print all enclosure components in PLA using a 0.4 mm nozzle and a 0.2 mm layer height.
- Maintain the original model scale to preserve component dimensions and mounting clearances.
- Remove support material and clean the printed openings before installing electronic components.
- Perform a dry fit before final assembly to identify potential dimensional interference.
- Adjust the sliding cover clearance if required by the printer's dimensional accuracy.
- Hot-melt glue may be used to reinforce structural or load-bearing components after confirming their positions.
- Keep adhesive away from sensor openings, electrical contacts, moving controls, the battery and removable covers.
- Maintain sufficient clearance around the PMS5003 air inlet and outlet to prevent airflow obstruction.
- Route jumper wires carefully to avoid interference with the sensors, enclosure cover and rotary encoder.

Photographs of the completed enclosure, internal wiring and assembled prototype are available in [System Integration and Assembly](../system-integration-and-assembly/).
