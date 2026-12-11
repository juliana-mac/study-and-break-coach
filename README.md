## Study & Break Coach

Tier 2: (max. 20/20)

## Concept
**The Study & Break Coach (Tier 2)** helps students follow a study routine at their desk. An ultrasonic sensor estimates desk attendance, pausing study-time counting after a sustained absence; it measures attendance, not concentration or computer screen time. A DHT11 and an LDR provide advisory temperature and relative-brightness readings. Students can choose a saved routine or configure a one-off session in the Node-RED dashboard, then use the IR remote for simple controls. The Arduino gives local feedback with its LCD, RGB LED and buzzer. The dashboard shows live sensor information, study-time statistics and a seven-day history over a USB serial connection.

On the dashboard's **Settings** page, set the minimum and maximum acceptable
temperatures. The default range is 18–24 °C, inclusive. Home shows blue for
too cold, green for acceptable, and red for too hot. Settings are saved in
the current browser's local storage; clearing browser data removes them. The
DHT11 is accurate to approximately ±2 °C, so this advice is approximate.

## Arduino sketch

Start with [`arduino.ino`](arduino/arduino.ino) to follow the program, or see the
[Arduino setup guide](arduino/README.md) for wiring and upload instructions.