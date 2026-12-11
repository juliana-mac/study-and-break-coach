# Arduino setup

`arduino.ino` reads an ultrasonic distance sensor, a DHT11 temperature sensor and a photoresistor (LDR). Each pass sends one line over USB serial, then pauses for 30 ms.

The 16×2 LCD shows the study timer on row 1 and the latest valid temperature,
relative brightness and distance on row 2, for example `21.2C 38% 16cm`.
Node-RED runs the countdown; the Arduino displays the last timer value it
received, or `--:--` before the first update or when idle. On row 2, missing
readings show dashes after the last valid value is 10 seconds old, or
immediately if there has never been a valid reading.

## Code layout

- **`arduino.ino`** contains only `setup()` and `loop()`. Start here to see what the Arduino does in order.
- **`Sensors.cpp`** sets the sensor pins, reads the sensors and converts raw light counts to a percentage.
- **`LcdDisplay.cpp`** sets the LCD pins and decides what text to show on each row.
- **`NodeRedSerial.cpp`** reads timer messages and sends sensor data as JSON.

Each `.h` file lists what the rest of the sketch can use from that feature. To
change how a feature works, open its `.cpp` tab. Keep the files together in
the `arduino` folder; the Arduino IDE compiles them together automatically.

## What you need

- Arduino Uno and a USB cable
- HC-SR04 ultrasonic sensor
- DHT11 temperature and humidity sensor
- Photoresistor (LDR) and a fixed resistor (about 10 kΩ) for a voltage divider
- 16×2 parallel LCD (HD44780-compatible, not I²C) and a 10 kΩ potentiometer for contrast
- Breadboard and jumper wires
- [Arduino IDE](https://www.arduino.cc/en/software)

## 1. Wire the board

Power the breadboard rails from the Arduino **5V** and **GND** pins.

| Sensor | Sensor pin | Arduino pin |
| --- | --- | --- |
| HC-SR04 | VCC | 5V |
| HC-SR04 | GND | GND |
| HC-SR04 | TRIG | D10 |
| HC-SR04 | ECHO | D11 |
| DHT11 | VCC | 5V |
| DHT11 | DATA | D9 |
| DHT11 | GND | GND |
| LDR divider | LDR between 5V and the junction | 5V |
| LDR divider | Junction of LDR and 10 kΩ resistor | A1 |
| LDR divider | 10 kΩ resistor from junction | GND |

Wire the LCD in 4-bit mode:

| LCD pin | Connect to |
| --- | --- |
| VSS, R/W | GND |
| VDD | 5V |
| VO (contrast) | Center pin of the potentiometer |
| RS | Arduino D7 |
| E (enable) | Arduino D6 |
| D4 | Arduino D5 |
| D5 | Arduino D4 |
| D6 | Arduino D3 |
| D7 | Arduino D2 |

Connect the potentiometer's outer pins to 5V and GND. Leave LCD pins D0–D3
unconnected. For the backlight, follow your LCD module's instructions; some
modules need a series resistor.

The pin settings in [`Sensors.cpp`](Sensors.cpp) and
[`LcdDisplay.cpp`](LcdDisplay.cpp) match these tables.

## 2. Install and open the sketch

1. Install the Arduino IDE.
2. In Library Manager, install **DHT sensor library** by Adafruit (with its dependencies) and **LiquidCrystal** by Arduino if they are not installed.
3. Open [`arduino.ino`](arduino.ino) from the `arduino` folder. The IDE requires the folder and primary `.ino` file to have the same name.

## 3. Select board and port

1. Connect the Arduino via USB.
2. **Tools → Board → Arduino AVR Boards → Arduino Uno**.
3. **Tools → Port** and pick the port marked as Arduino (for example `COM3`).

## 4. Upload

1. Click **Verify** (checkmark) to compile.
2. Click **Upload** (arrow). Wait for "Done uploading".

## 5. Check the output

Open **Tools → Serial Monitor** and set the baud rate to **9600**. You should see repeated JSON lines like this:

```json
{"distance":23.45,"temperature":22.10,"lightAnalogValue":512,"lightRelativePercent":50}
```

Unavailable distance, temperature and brightness readings are reported as
`null`. The raw light ADC count is still shown, including endpoint values:

```json
{"distance":null,"temperature":null,"lightAnalogValue":0,"lightRelativePercent":null}
```

Quick tests:

- Move your hand in front of the ultrasonic sensor: `distance` changes in centimetres. `null` means no complete echo was received within the 12 ms timeout.
- Gently warm the DHT11: `temperature` changes in degrees Celsius. The sketch samples it about every two seconds. `null` means the read failed.
- Cover the LDR: `lightAnalogValue` and `lightRelativePercent` change. If `lightAnalogValue` is 0 or 1023, `lightRelativePercent` is `null`. This can indicate a disconnected divider, but an extreme light level can also produce an endpoint reading.
- In Serial Monitor, select **New Line** and send `T:25:00`. The first LCD row should show `25:00`. Send `T:--:--` to display dashes again.

Close Serial Monitor before connecting Node-RED; only one program can use the
port at a time. In the [Node-RED flow](../node-red/flows.json), set the shared
serial port to your board's port (the flow defaults to `COM3`) at **9600 baud**.

## Troubleshooting

| Problem | Fix |
| --- | --- |
| Port not listed | Try another cable or USB port (some cables are charge-only). |
| Garbled serial output | Set the baud rate to 9600 in Serial Monitor or Node-RED. |
| Always `null` distance | Check TRIG/ECHO wiring (D10/D11) and 5V/GND. |
| Temperature is missing or wrong | Check the DHT11 VCC, DATA (D9), and GND connections. Add a pull-up resistor between DATA and VCC if required by your DHT11 module. |
| LCD is blank or shows solid blocks | Adjust the contrast potentiometer and check the LCD pin connections above. |
| Upload fails | Close other programs using the serial port (such as Node-RED) and retry. |

## Brightness readings

`lightAnalogValue` is the raw ADC count (0–1023). `lightRelativePercent` is
relative brightness, not lux: the sketch calculates `count / 1023 × 100` and
rounds to the nearest whole percent. Raw counts of 0 and 1023 are reported as
`null` for the percentage; other counts can still round to 0% or 100%.
