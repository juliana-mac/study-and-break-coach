# Hardware setup

Use this guide to gather the parts and connect them to the Arduino Uno. When
you're ready to upload the sketch, follow the
[Arduino setup guide](../arduino/README.md).

## Parts

| Part | Quantity | Used for |
| --- | --- | --- |
| Arduino Uno + USB cable | 1 | Runs the sketch and connects to Node-RED |
| Breadboard | 1 | Shares 5V and GND between the parts |
| Jumper wires | About 30 | Connections |
| HC-SR04 ultrasonic sensor | 1 | Desk presence (distance) |
| DHT11 temperature sensor | 1 | Desk temperature |
| Photoresistor (LDR) | 1 | Relative desk brightness |
| 10 kΩ resistor | 1 | Voltage divider with the LDR |
| 16×2 LCD (HD44780, parallel, not I²C) | 1 | Timer and live readings |
| 10 kΩ potentiometer | 1 | LCD contrast |
| Resistor for the LCD backlight (for example 220 Ω) | 1 | Only if your LCD module needs one |
| IR receiver module + Elegoo IR remote | 1 | Pause, resume and stop the study session |

The RGB LED and buzzer described in the
[project concept](project-concept.md#4-components-and-their-role) are planned.
The current sketch does not use them yet.

## Wiring instructions

Unplug the USB cable before wiring. The diagram gives you a visual overview;
use the tables below to connect each part to the correct pin.

![Wiring diagram v3](wiring-diagrams/wiring-diagram-v3.png)

Notes on the diagram:

- Tinkercad has no DHT11, so the diagram shows a different temperature sensor in its place. Wire the DHT11 as described in step 3.
- Earlier versions of the diagram are in [`wiring-diagrams`](wiring-diagrams/).

### 1. Power rails

1. Connect Arduino **5V** to the breadboard's **+** rail.
2. Connect Arduino **GND** to the breadboard's **−** rail.

Every "5V" and "GND" below means these rails.

### 2. HC-SR04 ultrasonic sensor

| HC-SR04 pin | Connect to |
| --- | --- |
| VCC | 5V |
| TRIG | D12 |
| ECHO | D13 |
| GND | GND |

Aim the sensor at the student's seat.

### 3. DHT11 temperature sensor

| DHT11 pin | Connect to |
| --- | --- |
| VCC | 5V |
| DATA | D9 |
| GND | GND |

A bare DHT11 (without a module board) needs a 10 kΩ pull-up resistor between DATA and VCC. Modules usually have one built in.

### 4. LDR brightness sensor

The LDR and 10 kΩ resistor form a voltage divider. Their shared connection is
the **junction**.

| Connection | From | To |
| --- | --- | --- |
| LDR | 5V | Junction |
| 10 kΩ resistor | Junction | GND |
| Signal wire | Junction | A1 |

More light gives a higher reading on A1.

### 5. 16×2 LCD (4-bit mode)

| LCD pin | Connect to |
| --- | --- |
| VSS | GND |
| VDD | 5V |
| VO (contrast) | Middle pin of the potentiometer |
| RS | D7 |
| R/W | GND |
| E (enable) | D6 |
| D0–D3 | Not connected |
| D4 | D5 |
| D5 | D4 |
| D6 | D3 |
| D7 | D2 |
| A (backlight +) | 5V, through a resistor if your module needs one |
| K (backlight −) | GND |

Connect the potentiometer's outer pins to 5V and GND, then turn it to adjust
the contrast.

### 6. IR receiver

| IR receiver pin | Connect to |
| --- | --- |
| Y (signal) | D11 |
| R (VCC) | 5V |
| G (GND) | GND |

Aim the receiver toward where you'll use the remote. Press ▶|| to pause or
resume the study session, or FUNC/STOP to stop it.

### Pin summary

| Arduino pin | Connected to |
| --- | --- |
| D2, D3, D4, D5 | LCD D7, D6, D5, D4 |
| D6 | LCD E |
| D7 | LCD RS |
| D9 | DHT11 DATA |
| D11 | IR receiver signal |
| D12 | HC-SR04 TRIG |
| D13 | HC-SR04 ECHO |
| A1 | LDR junction |

These pins match [`Sensors.cpp`](../arduino/Sensors.cpp),
[`LcdDisplay.cpp`](../arduino/LcdDisplay.cpp) and
[`Remote.cpp`](../arduino/Remote.cpp). If you move a connection, update both
the code and this guide.

## Wiring problems

After uploading the sketch, use the checks in the [Arduino setup guide](../arduino/README.md#check-the-output). If a reading is wrong:

| Problem | Check |
| --- | --- |
| Distance is always `null` | TRIG on D12, ECHO on D13, and the 5V and GND connections. Nothing may be within range. |
| Temperature is always `null` | DHT11 DATA on D9, VCC and GND. Add a pull-up resistor for a bare DHT11. |
| Brightness percentage is `null` (raw value 0 or 1023) | The LDR, the 10 kΩ resistor and the A1 wire at the junction. |
| LCD is blank or shows solid blocks | Turn the contrast potentiometer, then check the LCD pins above. |
| LCD backlight is off | Backlight pins A and K. |
| Remote does nothing | Signal on D11, VCC and GND. Aim at the receiver and press Play/Pause again; a press can be missed while the DHT11 is being read. |
