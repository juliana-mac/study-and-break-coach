## Study & Break Coach

Tier 2: (max. 20/20)

## Concept
**The Study & Break Coach (Tier 2)** helps students follow a study routine at their desk. An ultrasonic sensor estimates desk attendance, pausing study-time counting after a sustained absence; it measures attendance, not concentration or computer screen time. A DHT11 and an LDR provide advisory temperature and relative-brightness readings. Students can choose a saved routine or configure a one-off session in the Node-RED dashboard, then use the IR remote for simple controls. The Arduino gives local feedback with its LCD, RGB LED and buzzer. The dashboard shows live sensor information, study-time statistics and a seven-day history over a USB serial connection.

On the dashboard's **Settings** page, set the minimum and maximum acceptable
temperatures. The default range is 18–24 °C, inclusive. Home shows blue for
too cold, green for acceptable, and red for too hot. Settings are saved in
the current browser's local storage; clearing browser data removes them. The
DHT11 is accurate to approximately ±2 °C, so this advice is approximate.

The Settings page also sets the **desk distance** (default 100 cm, allowed
15–190 cm). You count as present when the ultrasonic sensor measures less than
this distance. The browser sends the distance to Node-RED when you save and
whenever the Settings page opens. After Node-RED restarts, 100 cm is used
until the Settings page is opened.

Home shows **live statistics** for temperature and relative brightness: a
moving average and a trend (↑ rising, ↓ falling or → stable). Readings are
sampled at most once per second. The moving average uses the newest 10
samples. The trend compares the newest half of the **trend window** (default 30
seconds, configurable from 5 to 120 on the Settings page) with the older half.
If the halves differ by less than the **trend tolerance**, the trend is stable.
Both tolerances are set on the Settings page: temperature 0.1–5 °C (default
0.5 °C) and brightness 0.5–25 percentage points (default 2). A short window
reacts quickly; a longer window notices slow changes, such as cooling, but
reacts later. While you are away,
the presence indicator shows how long the current absence has lasted, counted
by Node-RED once per second. A missed ultrasonic echo keeps the last confirmed
presence; after 10 seconds without valid data, the statistics are marked stale
and presence becomes unknown. **Reset statistics** on the Settings page clears
the statistics and restarts the away timer, without changing settings, the
study session or the history charts.

## Arduino sketch

Start with [`arduino.ino`](arduino/arduino.ino) to follow the program, or see the
[Arduino setup guide](arduino/README.md) for wiring and upload instructions.