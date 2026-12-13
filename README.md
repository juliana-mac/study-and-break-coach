# Study & Break Coach

## Concept

The Study & Break Coach helps students stick to a study routine at their desk.
An Arduino Uno uses an ultrasonic sensor to estimate desk presence, while a
DHT11 and photoresistor track temperature and relative brightness. The
Node-RED dashboard brings together study and break timers, live readings,
statistics and history. The LCD shows the timer and current sensor readings,
and the IR remote handles basic controls. The coach tracks desk attendance;
it cannot tell whether someone is concentrating or measure their screen time.
Temperature and brightness readings are guidance, not calibrated measurements.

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
2. **Upload the Arduino sketch:** install the [Arduino IDE](https://www.arduino.cc/en/software) and the [required libraries](arduino/README.md#required-libraries) (ArduinoJson 7, DHT sensor library, LiquidCrystal and IRremote). Open `arduino/arduino.ino`, select **Arduino Uno** and its USB **COM port**, then upload. See the [Arduino setup guide](arduino/README.md) for details.
3. **Install Node-RED packages** in your Node-RED user directory:

   ```powershell
   cd $env:USERPROFILE\.node-red
   npm install @flowfuse/node-red-dashboard node-red-node-serialport
   ```

   The current flow uses built-in Function nodes for live statistics, so
   `node-red-node-smooth` is not required.

4. **Set the serial port:** edit the `COM3` serial-port setting in `node-red/flows.json` to match the Arduino port. Use the same port selected in the Arduino IDE, and close Serial Monitor before starting Node-RED.
5. **Start the flow** from the repository root with `node-red .\node-red\flows.json`. Open the dashboard at <http://localhost:1880/dashboard>.

## Video

The video is unlisted on YouTube and can be watched by anyone with the link: [Watch the video](https://youtu.be/lZBBkf8Zd8U).

## Process & reflection

The project grew from early sensor and wiring tests into a Node-RED dashboard with live statistics, an LCD timer, remote controls and saved profiles, following the [initial project concept](docs/initial-project-concept.md). A few ideas are still on the to-do list: the remote can pause, resume and stop, but it cannot browse profiles or confirm a new session, early break or stop request. I also did not add the planned automatic pause after a sustained absence from the desk. The concept suggested a 15-minute long break after every four study sessions; in the current timer, both the long-break duration and interval can be changed, and the next study phase starts automatically when a break ends. The RGB LED and buzzer are still planned, too.

Getting the IR remote working was my biggest challenge. I hadn't realized it needed the IRremote library (`IRremote.hpp`). Copilot and ChatGPT helped me understand the library and identify the button codes. Once I mapped those codes to actions, adding the controls was much easier.

Next time, I would plan my time better and check for existing Node-RED nodes before coding things like averages. I would also make the wiring diagram match the actual parts and use consistent wire colors for each function. Tinkercad was missing some of the components in the real setup, so making an accurate diagram was difficult.

**Tools and sources:** Arduino IDE, Node-RED Dashboard 2, IRremote, GitHub Copilot, and ChatGPT. Background sources included Seppänen, Fisk & Lei (2006) and CCOHS lighting guidance, as listed in the concept.

For the full documentation index, see [`docs/README.md`](docs/README.md).
