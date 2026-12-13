# Study & Break Coach

## Concept

The Study & Break Coach helps students follow a study routine at their desk. An
Arduino Uno uses an ultrasonic sensor to detect desk presence and a DHT11 and
photoresistor to monitor temperature and relative brightness. A Node-RED
dashboard provides study and break timers, live desk conditions, sensor
statistics and history. The LCD shows the timer and current sensor readings;
the IR remote provides simple routine controls. The coach estimates desk
attendance only—it does not measure concentration or computer screen time.
Temperature and brightness readings are advisory, not calibrated measurements.

## Tier

**Tier 2** (maximum 20/20).

## Live statistics

- **Temperature and brightness moving averages:** the latest 10 samples,
  sampled once per second, smooth sensor noise and make gradual changes easier
  to see.
- **Temperature minimum and maximum:** the same 10-sample window shows the
  recent temperature range.
- **Temperature and brightness trends:** rising, falling or stable arrows show
  the direction of change, helping students notice warming, cooling,
  brightening or dimming. The trend window (5–120 seconds) and each sensor's
  stability tolerance are configurable in Settings.
- **Current away duration:** counts the student's uninterrupted absence, so
  they can see how long they have been away from the desk.

## Run it

1. **Wire the hardware** using the [parts list and wiring guide](docs/hardware-setup.md).
2. **Upload the Arduino sketch:** install the [Arduino IDE](https://www.arduino.cc/en/software) and the [required libraries](arduino/README.md#required-libraries) (ArduinoJson 7, DHT sensor library, LiquidCrystal, IRremote). Open `arduino/arduino.ino`, choose **Arduino Uno** and its USB **COM port**, then upload. See the [Arduino setup guide](arduino/README.md).
3. **Install Node-RED packages** in your Node-RED user directory:

   ```powershell
   cd $env:USERPROFILE\.node-red
   npm install @flowfuse/node-red-dashboard node-red-node-serialport
   ```

   The current flow uses built-in Function nodes for live statistics, so
   `node-red-node-smooth` is not required.

4. **Set the serial port:** edit the `COM3` serial-port setting in `node-red/flows.json` to match the Arduino port. Use the same port selected in the Arduino IDE, and close Serial Monitor before starting Node-RED.
5. **Start the flow** from the repository root with `npm start`. Open the dashboard at <http://localhost:1880/dashboard>.

## Process & reflection

The project broadly followed the [initial project concept](docs/initial-project-concep.md), growing from sensor tests and wiring into a Node-RED dashboard with live statistics, an LCD timer, remote controls, and saved profiles. Some planned features remain incomplete: the IR remote currently supports pause/resume and stop, while remote profile browsing, session confirmation, early-break requests, and stop confirmation are not configured. I did not implement the planned use of the ultrasonic sensor's distance readings to pause the timer after a sustained absence and resume it when the student returns. The concept also proposed a 15-minute long break after every four study sessions. The current timer makes the long-break duration and interval configurable and resumes the study phase automatically when a break ends. The RGB LED and buzzer also remain planned.

My biggest challenge was getting the IR remote to work. I did not realize it required the IRremote library (`IRremote.hpp`). Copilot and ChatGPT helped me identify and understand the library and its button codes; once I could map those codes to actions, the configured controls became much easier to implement.

Next time, I would manage my time better, investigate existing Node-RED nodes before coding solutions such as averages, make a wiring diagram that matches the actual components, and standardize wire colors by function. Tinkercad did not include the exact components used in the real setup, which made a realistic diagram harder to create.

**Tools and sources:** Arduino IDE, Node-RED Dashboard 2, IRremote, GitHub Copilot, and ChatGPT. Background sources included Seppänen, Fisk & Lei (2006) and CCOHS lighting guidance, as listed in the concept.

For the full documentation index, see [`docs/README.md`](docs/README.md).
