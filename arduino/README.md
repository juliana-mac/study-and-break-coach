# Arduino setup

The sketch in `arduino.ino` reads an ultrasonic distance sensor, a DHT11 and a
photoresistor (LDR). It sends a line of JSON to Node-RED over USB on every
loop. The 30 ms delay and time spent sending each message set the update rate.

Pressing ▶|| (Play/Pause) on the IR remote sends `{"action":"resume"}` if
Node-RED says the timer is paused; otherwise, it sends `{"action":"pause"}`.
Node-RED sends the timer back once a second as a JSON line, for example
`{"status":"running","minutes":25,"seconds":0}`, so the remote stays in step
with the dashboard's Pause and Resume buttons. The FUNC/STOP button sends
`{"action":"stop"}` to end the current session.

Row 1 of the 16×2 LCD shows the session state and time remaining (`No session`,
`Ongoing: 25:00` or `Paused: 25:00`). Row 2 shows the latest temperature,
brightness and distance, for example `21.2C 38% 16cm`.

For the parts list and wiring, see [Hardware setup](../docs/hardware-setup.md).

## Communication with Node-RED

The sketch and Node-RED exchange one JSON object per line over USB serial at
9600 baud.

```mermaid
sequenceDiagram
    participant Sketch as Arduino sketch
    participant NR as Node-RED

    loop Every loop (30 ms delay plus serial transmission time)
        Sketch->>NR: Sensor readings<br/>{"distance":23.45,"temperature":22.1,"lightAnalogValue":512,"lightRelativePercent":50}
    end

    opt Remote button pressed
        Sketch->>NR: Remote command<br/>{"action":"pause"}, {"action":"resume"} or {"action":"stop"}
    end

    loop Every second, and after each start, pause, resume or stop
        NR->>Sketch: Study timer<br/>{"status":"running","minutes":25,"seconds":0}
    end
```

| Message | Direction | When | What happens |
| --- | --- | --- | --- |
| Sensor readings | Sketch → Node-RED | Every loop; serial speed limits the rate | Node-RED updates presence, desk conditions and charts. |
| Remote command | Sketch → Node-RED | ▶&#124;&#124; or FUNC/STOP pressed | The study timer pauses, resumes or stops. ▶&#124;&#124; sends `resume` only when the last timer status was `paused`. |
| Study timer | Node-RED → Sketch | Every second, and right after any timer action from the dashboard or remote | The LCD's first row shows `Ongoing`, `Paused` or `No session`. |

## Code layout

| File | What it does |
| --- | --- |
| `arduino.ino` | `setup()` and `loop()`. Start here. |
| `Sensors.cpp` | Sensor pins, sensor readings and the brightness percentage |
| `LcdDisplay.cpp` | LCD pins and the text on each row |
| `Remote.cpp` | Reads the IR remote with IRremote and picks pause, resume or stop |
| `NodeRedSerial.cpp` | Sends sensor JSON and remote commands, reads the timer JSON (uses ArduinoJson) |

Each `.h` file lists the functions and values available to the rest of the
sketch. Keep all the files in the `arduino` folder so the Arduino IDE can
compile them together.

## Required libraries

Install these in the Arduino IDE with **Tools → Manage Libraries…**:

| Library | Author | Version | Used by | Used for |
| --- | --- | --- | --- | --- |
| **ArduinoJson** | Benoit Blanchon | 7.x or newer | `NodeRedSerial.cpp` | Builds the sensor and remote JSON and reads the timer JSON from Node-RED. Version 6 does not compile. |
| **DHT sensor library** | Adafruit | Latest | `Sensors.cpp` | Reads the DHT11. When asked, click **Install all** to add its dependency, **Adafruit Unified Sensor**. |
| **LiquidCrystal** | Arduino | 1.0.7 (tested) | `LcdDisplay.cpp` | Drives the parallel-wired 16×2 LCD. **LiquidCrystal_I2C** is not a substitute. |
| **IRremote** | shirriff, z3t0, ArminJo | 4.7.1 | `Remote.cpp` | Decodes the Elegoo NEC remote at address `0x00`. Select the top **IRremote** result in Library Manager. |

IRremote's LED feedback is disabled because the Uno's built-in LED shares D13
with the ultrasonic sensor's ECHO signal. IRremote uses Timer2, so `tone()`
(for the planned buzzer) cannot be used at the same time without extra configuration.

## Upload the sketch

1. Install the [Arduino IDE](https://www.arduino.cc/en/software).
2. Install the [required libraries](#required-libraries).
3. Open [`arduino.ino`](arduino.ino).
4. Connect the Arduino by USB, then choose **Tools → Board → Arduino Uno** and **Tools → Port** (for example `COM3`).
5. Click **Upload** and wait for "Done uploading".

## Check the output

Open **Tools → Serial Monitor** and set it to **9600 baud**. You should see
lines like:

```json
{"distance":23.45,"temperature":22.1,"lightAnalogValue":512,"lightRelativePercent":50}
```

- Move your hand in front of the ultrasonic sensor: `distance` changes (cm).
- Warm the DHT11: `temperature` changes (°C), about every 2 seconds.
- Cover the LDR: `lightAnalogValue` (0–1023) and `lightRelativePercent` change.
- With **New Line** selected, send `{"status":"running","minutes":25,"seconds":0}`: the LCD's first row shows `Ongoing: 25:00`. Status `paused` shows `Paused: 25:00`; `idle` shows `No session`.
- Press ▶|| on the remote: `{"action":"pause"}` appears. Send a `paused` timer line, then press again: `{"action":"resume"}` appears.
- Press FUNC/STOP on the remote: `{"action":"stop"}` appears.

Missing readings are sent as `null`. Brightness is relative, not measured in
lux; its percentage is `null` when the raw value is 0 or 1023. If a reading
keeps showing `null`, check the [wiring problems](../docs/hardware-setup.md#wiring-problems).

Close Serial Monitor before starting Node-RED; only one program can use the
port. In the [Node-RED flow](../node-red/flows.json), set the serial port to
your board's port (default `COM3`) at 9600 baud.

## Troubleshooting

| Problem | Fix |
| --- | --- |
| Port not listed | Try another cable or USB port; some cables are charge-only. |
| Upload fails | Close Node-RED or Serial Monitor, then retry. |
| Garbled output | Set the baud rate to 9600. |
