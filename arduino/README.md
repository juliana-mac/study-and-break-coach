# Arduino setup

`arduino.ino` reads an ultrasonic distance sensor, a DHT11 temperature sensor
and a photoresistor (LDR). About every 30 ms it sends one line of JSON to
Node-RED over USB.

The 16×2 LCD shows the study timer from Node-RED on row 1 (`--:--` when idle)
and the latest temperature, brightness and distance on row 2, for example
`21.2C 38% 16cm`.

For the parts list and wiring, see [Hardware setup](../docs/hardware-setup.md).

## Code layout

| File | What it does |
| --- | --- |
| `arduino.ino` | `setup()` and `loop()`. Start here. |
| `Sensors.cpp` | Sensor pins, sensor readings and the brightness percentage |
| `LcdDisplay.cpp` | LCD pins and the text on each row |
| `NodeRedSerial.cpp` | Sends sensor JSON and receives the timer text |

Each `.h` file lists what the rest of the sketch can use. Keep all files in the
`arduino` folder; the Arduino IDE compiles them together.

## Upload the sketch

1. Install the [Arduino IDE](https://www.arduino.cc/en/software).
2. In **Library Manager**, install **DHT sensor library** by Adafruit (with its dependencies) and **LiquidCrystal** by Arduino.
3. Open [`arduino.ino`](arduino.ino).
4. Connect the Arduino by USB, then choose **Tools → Board → Arduino Uno** and **Tools → Port** (for example `COM3`).
5. Click **Upload** and wait for "Done uploading".

## Check the output

Open **Tools → Serial Monitor** at **9600 baud**. You should see lines like:

```json
{"distance":23.45,"temperature":22.10,"lightAnalogValue":512,"lightRelativePercent":50}
```

- Move your hand in front of the ultrasonic sensor: `distance` changes (cm).
- Warm the DHT11: `temperature` changes (°C), about every 2 seconds.
- Cover the LDR: `lightAnalogValue` (0–1023) and `lightRelativePercent` change.
- Send `T:25:00` with **New Line** selected: the LCD's first row shows `25:00`.

A missing reading is sent as `null`. The brightness percentage is relative,
not lux, and is `null` when the raw value is 0 or 1023. If a reading stays
`null`, see [wiring problems](../docs/hardware-setup.md#wiring-problems).

Close Serial Monitor before starting Node-RED; only one program can use the
port. In the [Node-RED flow](../node-red/flows.json), set the serial port to
your board's port (default `COM3`) at 9600 baud.

## Troubleshooting

| Problem | Fix |
| --- | --- |
| Port not listed | Try another cable or USB port; some cables are charge-only. |
| Upload fails | Close Node-RED or Serial Monitor, then retry. |
| Garbled output | Set the baud rate to 9600. |
