# Sensors sketch setup

`sensors.ino` reads an ultrasonic distance sensor, a TMP36 temperature sensor and a photoresistor (LDR). It prints the readings over USB serial every 500 ms.

## What you need

- Arduino Uno (or compatible) and a USB cable
- HC-SR04 ultrasonic sensor
- TMP36 temperature sensor
- Photoresistor (LDR) and a fixed resistor (about 10 kΩ) for a voltage divider
- Breadboard and jumper wires
- [Arduino IDE](https://www.arduino.cc/en/software)

## 1. Wire the board

Power the breadboard rails from the Arduino **5V** and **GND** pins. Reference: [`docs/sensors-wire-diagram.png`](../../docs/sensors-wire-diagram.png).

| Sensor | Sensor pin | Arduino pin |
| --- | --- | --- |
| HC-SR04 | VCC | 5V |
| HC-SR04 | GND | GND |
| HC-SR04 | TRIG | D10 |
| HC-SR04 | ECHO | D11 |
| TMP36 (flat side facing you) | Left (+Vs) | 5V |
| TMP36 | Middle (Vout) | A0 |
| TMP36 | Right (GND) | GND |
| LDR divider | LDR between 5V and the junction | 5V |
| LDR divider | Junction of LDR and 10 kΩ resistor | A1 |
| LDR divider | 10 kΩ resistor from junction | GND |

The pin numbers match the constants at the top of `sensors.ino`.

## 2. Install and open the sketch

1. Install the Arduino IDE.
2. Open `arduino/sensors/sensors.ino`. The IDE requires the folder and sketch name to match (`sensors`), so keep them as they are.

## 3. Select board and port

1. Connect the Arduino via USB.
2. **Tools → Board → Arduino AVR Boards → Arduino Uno**.
3. **Tools → Port** and pick the port marked as Arduino (for example `COM3`).

## 4. Upload

1. Click **Verify** (checkmark) to compile.
2. Click **Upload** (arrow). Wait for "Done uploading".

## 5. Check the output

Open **Tools → Serial Monitor** and set the baud rate to **9600**. You should see one JSON line every 500 ms:

```json
{"distanceCm":23.45,"temperatureC":22.10,"light":512,"lightPercent":50.05}
```

A sensor that is not connected (or gives an invalid reading) is reported as `null`:

```json
{"distanceCm":null,"temperatureC":null,"light":null,"lightPercent":null}
```

Quick tests:

- Move your hand in front of the ultrasonic sensor: `distanceCm` changes. `null` means nothing was detected within the timeout (about 30 ms).
- Pinch the TMP36: `temperatureC` rises. `null` means the reading is outside -40 to 125 °C, for example when it is unplugged.
- Cover the LDR: `light` changes. `null` means the reading is stuck at 0 or 1023, which usually means the divider is not connected. A fully dark LDR can occasionally read 0 and also show `null`.

## Troubleshooting

| Problem | Fix |
| --- | --- |
| Port not listed | Try another cable or USB port (some cables are charge-only). |
| Garbled text | Set the baud rate to 9600 (Serial Monitor and Node-RED). Only one program may read the port at a time, so close the Serial Monitor while Node-RED is connected. |
| Always `null` distance | Check TRIG/ECHO wiring (D10/D11) and 5V/GND. |
| Temperature is wrong or extreme | Check the TMP36 orientation. Reversed pins can make it hot. |
| Upload fails | Close other programs using the serial port (such as Node-RED) and retry. |

## Notes

- The temperature conversion assumes the default 5 V analog reference.
- The light percentage is relative (reading scaled to 0–100%), not lux.
- Close the Serial Monitor before running the Node-RED flow. Only one program can use the port at a time.
