# Study & Break Coach

## Concept

The Study & Break Coach helps students follow a study routine at their desk. An
Arduino Uno uses an ultrasonic sensor to detect desk presence and a DHT11 and
photoresistor to monitor temperature and relative brightness. A Node-RED
dashboard provides study and break timers, live desk conditions, sensor
statistics and history. The LCD shows the timer and current sensor readings;
the IR remote provides simple routine controls. The coach pauses counted study
time after a sustained absence. It estimates desk attendance only—it does not
measure concentration or computer screen time. Temperature and brightness
readings are advisory, not calibrated measurements.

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

For the full documentation index, see [`docs/README.md`](docs/README.md).
