# Computer Toolkit semester assignment guidance

This document extracts the assignment requirements and assessment guidance for the project. The **project brief is the source of truth** if any detail here is found to differ from the instructor's original instructions.

## Assignment at a glance

Build a creative, working object that measures something in the real world, analyses it live, and presents useful meaning on a dashboard. The assignment is worth 50% of the Computer Toolkit semester grade.

- **Hardware:** Arduino and sensors, inputs, outputs or actuators.
- **Software:** Arduino sketch and Node-RED flow/dashboard.
- **Connection:** Arduino Uno has no Wi-Fi; keep it connected to the laptop by USB. Exchange data in both directions over serial.
- **Analysis:** show more than raw readings. Node-RED should calculate live statistics and explain what the data means for the object's user.
- **Tier:** the chosen tier caps the maximum grade; the rubric determines the score up to that cap.

### System flow

1. Arduino sensors read real-world values.
2. Arduino sends readings over serial.
3. Node-RED receives and validates the messages.
4. Node-RED calculates live statistics and presents the dashboard.
5. Dashboard controls send commands back over serial; the Arduino responds.

## Kit parts and safety

Everything in the Starter Kit is allowed, and students may try components not used in class. Extra components may be purchased, but the project must still use at least the minimum number of kit parts for its tier.

| Type | Kit examples | Typical role |
| --- | --- | --- |
| Sensors | DHT11 temperature/humidity, ultrasonic distance, LDR photoresistor, thermistor, tilt switch | Measurements to analyse |
| Inputs | Joystick, IR receiver/remote, push buttons, potentiometer | User actions that may also be measured |
| Actuators | Servo, stepper and driver, DC motor and fan (with L293D or transistor), 5 V relay | Physical response to measurements or dashboard commands |
| Outputs | LCD1602, 1- and 4-digit 7-segment displays, RGB LED/LEDs, active or passive buzzer | Local feedback |
| Helpers | 74HC595 shift register, L293D motor driver, PN2222 transistors, diodes, power supply module, breadboard | Drive more outputs or provide power |

**Motor safety:** never power a motor directly from an Arduino pin. Use the driver board, L293D or a transistor, and the external power supply module for a stepper or DC motor.

## Tier requirements

Each tier includes every requirement in the tiers below it. The repository README must clearly state the selected tier and show its checklist ticked. Requirements are verified during the live demo; a missing requirement drops the project to the tier below.

| Tier | Maximum score | Intended for |
| --- | --- | --- |
| 1 | 12/20 | A solid project covering the essentials |
| 2 | 20/20 | A polished, two-way system with meaningful live statistics |

### Tier 1 — maximum 12/20

- A clear creative concept: what the object is, who uses it, and why its data matters.
- At least **2 different kit sensors**.
- At least **1 Arduino output or actuator** that reacts to sensor data (for example LED, buzzer, servo or LCD).
- Arduino sends data over serial.
- Node-RED validates and splits incoming messages when needed; malformed messages are ignored, not shown.
- Dashboard shows each sensor in real time, with at least one history chart and one gauge or level indicator.
- At least **2 live statistics** in Node-RED (for example minimum, maximum or average over the last N readings).
- At least **1 threshold alert** on the dashboard (for example notification or colour change).
- For one analog sensor, show the raw value (0–1023) next to the converted value, and explain the conversion.
- Clean, commented Arduino code using functions; avoid one 300-line `loop()`.

### Tier 2 — maximum 20/20

Everything in Tier 1, plus:

- At least **3 input components**, including at least **1 not used in class** (examples: joystick, IR remote, tilt switch, stepper).
- Two-way communication: at least **2 dashboard controls that change something on the Arduino** (for example button, switch, slider or text input changing a servo position, fan state, LCD message or mode).
- Adjustable thresholds from the dashboard rather than hard-coded values.
- At least **2 richer live-statistic types** from this list:
  - rolling/moving average;
  - rate of change or rising/falling/stable trend arrow;
  - number of threshold events;
  - time spent above a threshold;
  - minimum/maximum with timestamp.
  Include a reset button.
- At least **2 purposeful dashboard pages or tabs**, for example live view, statistics and settings.
- Custom styling with HTML/CSS in a template node (colours, layout or widget) consistent with the concept.

## Repository deliverables

Submit one Git repository link and one demo video.

The repository contains:

- `/arduino` — sketch (`.ino`), structured with functions and comments.
- `/node-red` — exported flow (`flows.json`) and a list of extra Node-RED nodes installed.
- `/docs` — wiring diagram (Tinkercad, Fritzing or a clean hand drawing) and at least **2 photos of the real setup**.
- `README.md`, with:
  - concept describing what the object does and for whom (**maximum 150 words**);
  - selected tier;
  - live statistics calculated and why they are useful to the user;
  - run instructions (libraries, COM port, Node-RED nodes);
  - process/reflection (**maximum 1 page**): plan versus what happened, biggest problem and solution, what to change next time, and sources/tools used.

Start the repository in the first week after vacation and commit as work progresses. The expected history is at least **10 meaningful commits spread over at least 3 different weeks**. One large deadline commit does not count as version control.

## Demo and defense

### Demo video

- Length: **2–3 minutes**.
- Show the physical object and dashboard at the same time (screen recording plus phone camera, or picture-in-picture).
- Demonstrate every requirement for the chosen tier.
- Submit an unlisted link or file via Canvas.

### Live demonstration and defense

- Demonstrate the setup running live and connected to Node-RED.
- Explain parts of the code and flow; be ready to make a small live change, such as changing a threshold or adding a statistic.
- No live demo means no assignment score. If hardware fails on the day, the video is backup evidence; the defense still takes place.
- Bring the working setup and laptop with Node-RED installed. Test beforehand with classroom power and USB.
- The defense contributes across all criteria. Any code or flow that the student cannot explain or adapt may be scored insufficient, even if it works.

## Timeline

The five-week plan is suggested rather than mandatory; the project may take longer or shorter. Planning is assessed through commit history and reflection.

| Week | Suggested goal | Visible repository progress |
| --- | --- | --- |
| 1 | Concept, tier choice, parts list, initial Arduino tests | README draft, first sketch |
| 2 | Sensors and outputs working on Arduino | Wiring diagram, sketch with functions |
| 3 | Initial Node-RED setup receives and parses data; first dashboard | First `flows.json` |
| 4 | Live statistics, alerts, two-way control, extra pages and styling | Updated flow, photos |
| 5 | Testing, polishing, README reflection and demo video | Final commit, video link |

- Submission deadline: **13 December, 23:59**.
- Live defense: **14 December**.

## Assessment rubric

The rubric scores six criteria out of 20. The verified tier caps the result; for example, a project earning 17/20 on the rubric but verified only at Tier 1 receives at most 12/20.

| Criterion | Points | Insufficient | Sufficient | Good | Excellent |
| --- | ---: | --- | --- | --- | --- |
| Arduino and hardware | 4 | Setup unreliable; one long code block without structure | Works for demo; code runs but is hard to follow | Reliable wiring; functions, comments and sensible names | Robust, tidy build; clear structure and non-blocking timing (`millis()` rather than `delay()` where it matters) |
| Communication and data processing | 3 | No consistent message format or regex | Working format and simple regex | Documented format both ways; regex validates/rejects bad messages; correct raw-to-unit conversions | Clean, extensible protocol; student fluently explains regex and conversions (10-bit ADC, bytes) |
| Live statistics and insight | 3 | Only raw values | Required statistics calculated correctly | Statistics fit the concept and are clearly visualised | Statistics provide useful insight beyond the basics |
| Node-RED dashboard and interactivity | 4 | Incomplete or confusing | Required widgets present and live | Clear layout, meaningful controls, consistent styling | Polished, intuitive dashboard, own HTML/CSS, interaction feels like a product |
| Creativity and concept | 3 | Random collection of sensors, no story | Concept exists but is loosely connected to hardware | Coherent object; sensors, outputs and dashboard serve one purpose | Original, surprising idea, well executed and presented |
| Process, version control and reflection | 3 | Few/last-minute commits; no reflection | Regular commits; reflection describes what happened | Commits show a plan; honest reflection with concrete lessons | Disciplined Git use; reflection shows insight into strategy and growth; strong defense |

## Rules and academic integrity

- This is an **individual project**. Students may help each other debug and discuss ideas, but every line of submitted code and every flow must be their own.
- Copying someone else's code is plagiarism and results in 0/20, reported under exam regulations.
- Tutorials, the Arduino manual, forums and AI assistants may be used for learning and debugging. List sources and AI tools in the README.
- Anything submitted must be explainable and changeable by the student during the defense.
- Late submission reduces the grade unless the instructor is emailed before the deadline with a reason for lateness. Not attending class during defense week results in 0 for the project.
