# Sensors sketch setup

`sensors.ino` reads an ultrasonic distance sensor, a DHT11 temperature sensor and a photoresistor (LDR). It prints the readings over USB serial every 30 ms.

## What you need

- Arduino Uno (or compatible) and a USB cable
- HC-SR04 ultrasonic sensor
- DHT11 temperature and humidity sensor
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
| DHT11 | VCC | 5V |
| DHT11 | DATA | D9 |
| DHT11 | GND | GND |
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

Open **Tools → Serial Monitor** and set the baud rate to **9600**. You should see one JSON line every 30 ms:

```json
{"distance":23.45,"temperature":22.1,"light":512}
```

A sensor that is not connected (or gives an invalid reading) is reported as `null`:

```json
{"distance":null,"temperature":null,"light":null}
```

Quick tests:

- Move your hand in front of the ultrasonic sensor: `distance` changes. `null` means no echo was received within the timeout (12 ms).
- Warm the DHT11: `temperature` changes. `null` means the DHT11 could not return a valid reading.
- Cover the LDR: `light` changes. `null` means the reading is stuck at 0 or 1023, which usually means the divider is not connected. A fully dark LDR can occasionally read 0 and also show `null`.

## Troubleshooting

| Problem | Fix |
| --- | --- |
| Port not listed | Try another cable or USB port (some cables are charge-only). |
| Garbled text | Set the baud rate to 9600 (Serial Monitor and Node-RED). Only one program may read the port at a time, so close the Serial Monitor while Node-RED is connected. |
| Always `null` distance | Check TRIG/ECHO wiring (D10/D11) and 5V/GND. |
| Temperature is missing or wrong | Check the DHT11 VCC, DATA (D9), and GND connections. Add a pull-up resistor between DATA and VCC if required by your DHT11 module. |
| Upload fails | Close other programs using the serial port (such as Node-RED) and retry. |

## Notes

- The DHT11 reports temperature in degrees Celsius.
- The `light` property is the raw analog reading (0–1023), not lux or a percentage.
- Close the Serial Monitor before running the Node-RED flow. Only one program can use the port at a time.
