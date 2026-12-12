# Kitchen AirBalance – Dimension Table and Tolerances

## Overview

The final Kitchen AirBalance enclosure has four FDM-printed PLA parts (body, cover, knob cover, screen cover) and two laser-cut 5 mm acrylic parts, built around 13 electronic components. All dimensions are in millimetres (mm), stated as length × width × height unless noted.

Printed-part sizes were measured from the final SolidWorks STEP/STL exports (December 2026). Component sizes come from the Phase 1 component models, which were built from caliper measurements and datasheets.

| Source code | Meaning |
| --- | --- |
| M | Measured with calipers on the actual part |
| O | Official datasheet or product page |
| R | Industry standard or common value |
| P | Estimated from photos |
| CAL | Calculated from other values |
| TBD | Still to be confirmed |

## Electronic components and sensors

Overall sizes exclude cables and wires unless stated. Values marked M override datasheet values where the two differ.

| ID | Component | Overall size (mm) | Key details | Source |
| --- | --- | --- | --- | --- |
| C01 | Arduino MKR WiFi 1010 on breadboard (assembly) | 90.69 × 56.73 × 20.83 | Breadboard 82.94 × 56.73 × 9.49; Arduino overhangs the breadboard by 7.75 at the USB end (includes 1.4 USB connector protrusion past the PCB edge); header pins in columns c and i | M |
| C02 | Plantower PMS5003 particulate sensor | 50.15 × 21.16 × 38.17 | 4 × M2 mounting holes on the back (pitch 45 × 33); 8-pin connector; keep fan inlet and outlet clear (10 mm outlet zone) | M (connector and inlet positions O/TBD) |
| C03 | Pimoroni PMS5003 breakout | PCB 17.81 × 18.06; 13.1 high with connector | Connector height 3.0; ribbon cable to PMS5003 (length shown as 100 in the model) | M, CAL, cable P/TBD |
| C04 | Adafruit SHT41 temperature/humidity | PCB 24.95 × 17.52; 4.55 above PCB | 2 × STEMMA QT connectors; datasheet height 4.8, measured 4.55 used | M |
| C05 | GY-SGP41 VOC/NOx sensor | PCB 13.26 × 10.41 | Mounting hole Ø3.2 at (9.9, 3.3); 4 pins | M, hole P/TBD |
| C06 | 0.96 in OLED display (SSD1306) | PCB 27.37 × 24.87 | Glass, display area and FPC tail modelled; 4 slotted holes; header spacer 1.61 (CAL) vs 2.5 (M on loose header) | M, holes P/TBD |
| C07 | NeoPixel ring, 24 LEDs | Ø66.2 OD / Ø52.33 ID × 3.25 | 2 mm rear zone for solder joints and wires | M |
| C08 | Rotary encoder with knob (KY-040) | 32.2 × 19.2 × 29.36 | PCB 26 × 19; M7 thread, 7 long; shaft 20; knob Ø15 × 16.5; push travel 1.5; PCB holes Ø3 | O (product page, Alps EC11), height M, holes P/TBD |
| C09 | DC motor with 3-blade propeller | Motor 28.24 long, 19.84 wide, 14.91 across flats (18.01 with terminals); propeller Ø53.2 | Propeller sweep zone Ø53.2 × 15; propeller is larger than the ring inner diameter (52.33) | M, blade geometry P |
| C10 | Round push button | Head Ø17.59 × 8.7; 23.60 total length | Hex nut 14.01 across flats × 2.00; thread modelled as M12 × 1 | M, thread P/TBD |
| C11 | LiPo battery, JST-PH lead | 61.95 × 34.69 × 4.71 | JST PHR-2 plug 6.85 × 5.80 × 4.50 (orientation TBD) | M |
| C12 | Motor driver (reserved space) | 30 × 25 × 20 | Driver not selected; space reserve only | P |
| C13 | Dupont jumper wires and headers | Header spacer 2.5 high | Dupont housing about 14 × 2.54; allow 8 mm bend radius at cable exits | M, others P |

## 3D-printed enclosure parts

All four parts print together on one Bambu Lab H2D plate in PLA with a 0.4 mm nozzle. Sizes are bounding boxes measured from the final STL files; volume is the solid model volume.

| Part | Bounding box (mm) | Solid volume (cm³) | Measured features | Print orientation |
| --- | --- | --- | --- | --- |
| Body | 120 × 170 × 105 | 372.8 | Side walls 5.0 thick; footprint tapers from 120 wide at the front to about 60 at the back; top rim has a 3 mm deep slot (114 wide at the front) with a 2 mm lip above it (108 wide at the front) for the sliding cover; inner ledge below the slot supports the cover | Open side up, tree supports for the overhang under the lip |
| Cover | 114 × 167 × 5 | 72.1 | Two-step edge: lower step 2.5 thick at full width (114 at the front), upper step 2.5 thick and 3 mm narrower per side (108 at the front); slides in from the open front of the body | Flat |
| Knob cover | 37.54 × 45.97 × 3 | 2.5 | Central opening about 21.7 × 27.6 | Flat |
| Screen cover | 45.60 × 24.52 × 3 | 2.6 | Flat plate | Flat |

Whole H2D plate layout: X 53–297 × Y 47–273 mm, 10 mm between parts.

## Laser-cut acrylic parts

Both acrylic parts are laser-cut. The rectangular screen window is made from 5 mm clear acrylic, and the LED ring diffuser is made from 3 mm translucent acrylic. The parts are designed to fit directly into their matching openings.

| Part | Size (mm) | Material | Related component |
| --- | --- | --- | --- |
| LED ring diffuser | Ø70 OD / Ø50 ID | 3 mm translucent acrylic | NeoPixel ring (Ø66.2 / Ø52.33) |
| Screen window | 26 × 19 | 5 mm clear acrylic | OLED display |

### Assembly and fit

- Insert the rectangular clear acrylic panel into the opening on the screen side.
- Place the circular translucent acrylic ring in the opening above the NeoPixel LED ring.
- The acrylic parts are designed for a close, snug fit. If the laser-cut openings and 3D-printed enclosure are made to accurate dimensions, both parts can be fitted directly without glue.
- Check the fit before final assembly. If manufacturing tolerances make a part too tight, lightly sand the edge or adjust the opening; glue is not required for a correctly fitting part.

## Tolerances and clearances

The design uses 0.20 mm per side as the standard fit clearance for PLA printed on a 0.4 mm nozzle. Component measurements carry ±0.02 mm caliper uncertainty, which is small next to the printing tolerance.

### Manufacturing tolerances

| Process | Typical tolerance | Effect on the design |
| --- | --- | --- |
| FDM, PLA, 0.4 mm nozzle, 0.2 mm layers (Bambu Lab H2D) | ±0.1 to ±0.2 mm in X/Y; Z steps of 0.2 mm | Holes and slots print slightly undersize; first layer may spread outward (elephant's foot) |
| PLA shrinkage on cooling | About 0.2–0.5 % | Up to about 0.3–0.8 mm over the 170 mm body length |
| CO₂ laser cutting, 5 mm acrylic | Kerf about 0.1–0.2 mm in total | With no kerf compensation, outer edges come out about 0.05–0.1 mm undersize per edge and inner holes the same amount oversize |

These are typical values for the processes, not measured on this printer.

### Design clearances

These clearances were set as parameters in the Phase 2 fit sleeves and apply to every component pocket.

| Parameter | Value (mm) | Purpose |
| --- | --- | --- |
| Fit clearance (per side) | 0.20 | Gap between a component and its pocket wall; 0.15 is tight, 0.25–0.30 is loose |
| Battery clearance (per side) | 0.50 | 0.20 + 0.30 extra, because LiPo pouches vary in size and can swell |
| Cable and connector openings | +0.60 per side | Extra room for plugs, USB and cable exits |
| Snap-fit interference | 0.25 | Snap bump 0.45 minus 0.20 clearance holds each PCB in place |
| Wall thickness | 1.68 | 4 extrusion lines × 0.42 mm |
| Floor thickness | 1.2 | 6 layers × 0.2 mm |
| Pin and solder clearance below PCBs | 1.0 | Space for through-hole pins and solder joints |
| Push-button panel hole | Ø12.4 | M12 thread + 2 × 0.20 clearance |
| Encoder shaft hole | Ø7.6 | M7 thread + 0.6 clearance |
| Encoder mounting | M4 hole Ø4.5, nut trap 7.3 across flats | Holds the knob firmly when pressed |
| Maximum wall thickness at the knob | 2.48 | Thicker walls would block the 1.5 mm push travel |

### Cover-to-body fit

The cover and the body slot have the same nominal size, so the sliding fit has 0.00 mm clearance on each side. This was measured at five points along the length; the cover's 167 mm length also equals the slot depth. Vertically, the 2.5 mm lower step sits in a 3.0 mm slot, which leaves 0.5 mm play.

Printed line-to-line, the cover will likely bind or not slide in. A 0.20–0.25 mm offset on the cover's side faces (or the slot walls) would match the clearance used everywhere else.

### Open items

- Fit clearance 0.20 mm has not yet been confirmed by a test print.
- Push-button thread diameter (12.0 assumed) and encoder PCB hole positions are still estimates.

## Printing and assembly notes

Download the [H2D print-plate STL](./KAB%20Final%20-%20H2D%20Print%20Plate.stl). It contains the four enclosure parts arranged for printing on one plate.

- Print in PLA with a 0.4 mm nozzle and 0.2 mm layer height. Keep the model at 100% scale; the plate layout is designed for the Bambu Lab H2D.
- Allow for typical FDM variation of around ±0.1–0.2 mm in X/Y. Holes and slots may print undersize, and first-layer spreading can affect close-fitting features. The clearances in this document are design allowances; they have not yet been validated with a test print. Check the fit before assembling, and adjust the slicer or model if needed.
- The cover and body slot are nominally line-to-line. As noted above, this fit may bind after printing; a 0.20–0.25 mm clearance on each side may be needed.
- After a dry fit, hot-melt glue can be used to secure structural or load-bearing parts. Keep glue away from sensor openings, electrical contacts, wires, the sliding cover, and moving controls.
