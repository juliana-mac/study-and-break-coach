# Project concept: Study & Break Coach

**Status:** this is the agreed concept, not a description of what has been built or demonstrated. Update the README checklist only after each feature works on the real hardware.

**Target tier:** Tier 2 (maximum 20/20).

See [assignment-guidance.md](assignment-guidance.md) for the extracted tier requirements, deliverables, timeline, rubric and project rules.

## 1. Concept and audience

The Study & Break Coach is a desk companion for **one student at a fixed desk** whose laptop stays connected to the Arduino by USB. It helps the student follow a study routine they chose and notice when their desk might be too warm or too dark.

It answers three questions the raw sensor numbers do not:

- How much did I actually study today and this week, without counting the time I was away?
- Did I take real breaks away from the desk?
- Were my study conditions comfortable while I worked?

### What it does not claim

- Sitting at the desk shows **attendance, not concentration**. The coach never says the student was focused or distracted.
- It does not monitor screen time or computer activity, and it does not identify who is sitting there.
- Temperature and light warnings are **advice**, not proof that performance dropped.

### How it differs from the "Study buddy desk" example

The assignment lists a similar inspiration idea. This project goes further in its own direction:

- named, reusable study profiles and unsaved ad hoc routines;
- breaks that only start once the student actually leaves the desk;
- break suggestions that stay on screen until the break is over;
- separate tracking of completed, shortened and stopped sessions, and of interruptions;
- a seven-day history comparing study time with desk conditions.

## 2. A typical study routine

1. The student picks a saved profile from the dashboard or with the IR remote, or configures and launches an ad hoc routine on the dashboard.
2. They start the routine while detected at the desk. The first study session begins and the LCD shows the remaining time.
3. If they leave the desk for longer than the configured absence delay, counted study time pauses and an interruption is recorded. When they come back, a presence-paused session continues where it stopped; a manually paused session still requires Play or the dashboard's resume control.
4. When a study session ends, the dashboard asks them to step away and shows break suggestions. The break timer only starts once they actually leave.
5. If they come back early, the break keeps running and the suggestions stay visible until it ends.
6. When the break ends, the buzzer calls them back. When they are detected at the desk, the coach asks them to confirm before the next study session starts.
7. After the last study session, the routine ends without another break.

## 3. Agreed features

### Routines and profiles

Every routine, saved or ad hoc, uses the same settings:

| Setting | Meaning |
| --- | --- |
| Study session length | Minutes per study session |
| Short break length | Minutes between normal sessions |
| Long break length | Minutes of the longer break |
| Sessions before a long break | Finished study sessions that trigger the long break; completed and shortened sessions both advance this count |
| Number of study sessions | When the routine ends |

- **Default Pomodoro profile:** 25-minute study sessions, 5-minute short breaks, a 15-minute long break after every 4 sessions, 8 sessions in total. These are conventional timer settings, not scientifically required durations.
- **Custom profiles:** the student can create, name, edit and save their own profiles. Keep at most five saved profiles in total, including the initial Pomodoro profile. At the limit, disable creation with an explanation; editing and deleting remain available.
- **Ad hoc routine:** the student enters the settings just before starting. They are used once and not saved.
- For the demo, a short ad hoc routine (for example 1-minute sessions) shows the full cycle quickly.

### IR remote: simple controls, not configuration

The remote complements the dashboard. Profile creation and editing, ad hoc setup, thresholds, history and statistics resets stay on the dashboard. Once an ad hoc routine has been launched there, the remote can control it.

**Current sketch:** Play/Pause pauses or resumes an active session. Func/Stop immediately stops the routine. Both do nothing when no session is active. The remaining controls and confirmation behavior below are planned, not implemented.

| Planned remote button | Action |
| --- | --- |
| Up / Down | Browse saved profiles before starting; show the selection on the dashboard |
| Play | Start the selected profile, resume a manually paused session, or confirm the next study session; requires the student to be detected at the desk |
| Pause | Pause the current study session until Play or the dashboard's resume control |
| Func/Stop | Request an early break; press the same button again within five seconds to confirm |
| On/Off | Request to end the whole routine; press the same button again within five seconds to confirm; does not switch off Arduino power |
| Other buttons | Ignore without sound; numeric keys are reserved for the optional arithmetic challenge |

- Profile selection is unavailable during a routine.
- Func/Stop requests an early break only during a study session. Skipping a break remains a dashboard action.
- The first Func/Stop or On/Off press opens a prompt on the Study page naming the action and the button to press again. If Insights is open, switch to Study to show it. The request alone does not change the timer.
- Other remote actions and routine phase changes do not automatically switch pages.
- Confirmation requires two separate presses with a release between them; holding a button cannot confirm.
- A pending confirmation expires after five seconds or is cancelled by a phase change or another mapped action. The other action keeps its normal meaning; unmapped buttons are ignored.
- A single brief chirp acknowledges an accepted action or confirmation request. The dashboard shows the selection, pending request or resulting state. An unavailable mapped action shows an explanation without a success chirp.
- Held buttons must not repeatedly start, pause or confirm actions, or produce repeated acknowledgement chirps.
- The **LCD shows the timer and live readings**. Row 1 is the session state and remaining time (`No session`, `Ongoing: 25:00` or `Paused: 25:00`); row 2 is the current temperature, relative brightness and distance (for example `21.2C 38% 16cm`). It shows no profile menus, action feedback, confirmations or break suggestions; using these controls requires looking at the dashboard.

### Presence detection

- The ultrasonic sensor estimates whether the student is at the desk.
- The **desk distance** (how close counts as "at the desk") and the **absence delay** (how long away before study time pauses) are both configurable.
- Short movements within the absence delay are ignored.
- A presence-caused pause resumes automatically on return. A manual pause remains paused until explicitly resumed while the student is detected at the desk.

### Breaks

- Short and long breaks show **different suggestions on the dashboard**:
  - short break: stretch, look away from the screen, get water;
  - long break: go for a walk, make a coffee, listen to music, do a short workout.
- The device suggests these activities; it does not check that the student did them.
- The "step away" reminder stays until the student leaves.
- Break and return reminders use **different short buzzer patterns**, not a continuous alarm. No mute option is planned.

### Session outcomes and interruptions

Each study session ends with one **outcome**:

| Outcome | When it happens | Effect on the routine |
| --- | --- | --- |
| Completed | The session ran to its full length | Continues normally |
| Shortened | The student ended it early to take a break | Waits for departure, then starts the break and continues the routine normally |
| Stopped | The student ended the session or routine | The routine stops |

**Interruptions** are tracked separately. An interruption happens when the student is away for longer than the absence delay. A session can be interrupted and still end as completed.

- **Skipping a break** is possible through a visibly secondary, discouraged button. The routine then waits for confirmation before the next study session.

### Study conditions

| Condition | Default | Adjustable | Notes |
| --- | --- | --- | --- |
| Too warm | Above 24 °C | Yes, from the dashboard | Advisory starting point; the DHT11 is only accurate to about ±2 °C |
| Too dark | Set by the student for their own desk | Yes, from the dashboard | Uses relative brightness, not lux |

Warnings never pause or change the study timer. Humidity is not coached, and the coach does not control the room (no fan, motor or relay).

## 4. Components and their role

All parts come from the Starter Kit.

| Part | Type | Role in the concept |
| --- | --- | --- |
| Ultrasonic distance sensor | Sensor | Estimates whether the student is at the desk |
| DHT11 | Sensor | Measures desk temperature |
| Photoresistor (LDR) | Sensor (analog) | Measures relative desk brightness |
| IR receiver + remote | Input, not used in class | Selects saved profiles and handles simple routine controls, with dashboard feedback and same-button confirmation for early breaks and stopping |
| LCD1602 | Output | Shows the timer (row 1) plus temperature, brightness and distance (row 2) |
| RGB LED | Output | Shows the state at a glance, for example study, break, or a condition warning |
| Active or passive buzzer | Output | Plays the break and return reminders |

No motors are used, so no external power or driver board is needed.

## 5. Dashboard and insights

The dashboard runs in Node-RED on the connected laptop and has exactly two pages: **Study** and **Insights**. Use simple HTML/CSS sections, a dropdown and ordinary buttons, rather than nested profile tabs or extra settings pages.

### Page 1: Study

The entry page changes with the routine.

**Before starting:**

- A dropdown selects a saved profile and shows its durations and session count, with Start and Edit actions. The remote's Up/Down keys change the same selection.
- A "+ New profile" button opens a simple inline form. Disable it when all five saved-profile slots are occupied; a profile can be deleted to make room.
- A separate "Ad hoc routine" button opens the same configuration fields for a one-off routine. Starting it does not save a profile or occupy a slot.
- Profile creation and editing stay secondary to selecting and starting a routine.

**While a routine runs:**

- The main area shows the timer, current phase, session number/total and routine progress instead of profile setup.
- Show the controls appropriate to the phase: pause/resume, early break, stop, skip break or confirmation to start the next study session.
- Show step-away instructions, short/long-break suggestions, return prompts and pending remote confirmations here.
- Profile selection and editing are unavailable during the routine.

**Desk conditions at a glance:**

- Compact current temperature, relative brightness and desk-presence indicators remain visible.
- Too-warm and too-dim advice stays visible without interrupting the routine.
- Detailed sensor charts and historical analysis belong on Insights.

### Page 2: Insights

Arrange this page in three simple groups:

| Group | Contents |
| --- | --- |
| Live desk conditions | Current distance/presence, temperature and light; a live history chart and gauge or level indicator for each sensor; raw light ADC (0–1023) beside converted relative brightness; adjustable temperature/light limits, desk distance and absence delay |
| Live statistics | Temperature/light moving averages and trends, plus the current away time; Reset statistics |
| Day/week history | Today by default, with selectable day/week summaries across the latest seven days: study minutes, completed/shortened/stopped sessions, interruptions, intentional break minutes, absence-paused minutes and summarized temperature/light conditions |

- Sensors remain live while a routine runs and when no routine is running. Study-time statistics accumulate only during counted study time.
- Clear history is a separate, secondary action, not the live-statistics reset.
- Provide ordinary navigation back to Study for full routine controls.

Routine controls, timers, break guidance and confirmation prompts are not duplicated on Insights. The physical LCD shows only the timer and live sensor readings. A remote request requiring early-break/stop confirmation switches to Study as described in the remote controls section; other actions and phase changes leave the selected page unchanged.

### Live statistics

| Statistic | Why it is useful |
| --- | --- |
| Moving average of temperature and light | Smooths sensor noise so the student sees the real condition, not a jumpy number |
| Trend of temperature and light (↑ rising, ↓ falling, → stable) | Shows whether the desk is warming, cooling, brightening or darkening. It describes direction, not whether conditions are good |
| Away time | Shows how long the current uninterrupted absence has lasted |

Readings are sampled at most once per second. The moving average uses the newest 10 samples. The trend compares the newest half of a configurable trend window (default 30 seconds, 5–120 seconds on the Settings page) with the older half; differences below the configurable trend tolerance count as stable (temperature 0.1–5 °C, default 0.5 °C; brightness 0.5–25 percentage points, default 2). The away time is counted by Node-RED's 1-second tick, and a missed ultrasonic echo keeps the last confirmed presence. Statistics are marked stale, and presence becomes unknown, after 10 seconds without valid data; unknown time never counts as absence.

A **Reset statistics** button clears the averages and trends and restarts the away timer. It does not affect settings, the study timer or the history charts.

### Storage

- Profiles and history are stored in the **browser's local storage** on the laptop.
- History keeps only computed summaries per day (study time, sessions, breaks, interruptions, average temperature and light, time outside limits), not every sensor reading.
- If the browser storage is cleared, the data is lost. This is acceptable for a personal study tool.

## 6. Draft README concept (under 150 words)

> The Study & Break Coach is a desk companion for students following a chosen study routine. An ultrasonic sensor estimates desk attendance, pauses study counting after sustained absence, and starts breaks only once you step away. A DHT11 and a light sensor warn when the desk might be too warm or dark. Choose Pomodoro or a saved profile, or configure a one-off routine on the dashboard. The IR remote handles simple controls; ending a routine or taking an early break requires pressing the same button twice. The LCD shows the timer with current temperature, brightness and distance, while the dashboard displays confirmations and break suggestions. An RGB LED and buzzer provide local feedback. Node-RED shows daily progress, study time outside environmental limits, and seven-day insights. It measures attendance, not concentration, and offers advice rather than judgement.

## 7. Evidence and limitations

### Temperature

- Office-task research found performance peaks around 22 °C and declines above roughly 23–24 °C on average. The authors report high uncertainty, and the studies are about adult office work, not students. Source: Seppänen, Fisk & Lei, *Effect of temperature on task performance in office environment*, LBNL-60946, 2006. <https://eta-publications.lbl.gov/sites/default/files/lbnl-60946.pdf>
- Thermal comfort depends on clothing, activity and the person, so there is no single optimal study temperature.
- The DHT11 is accurate to about ±2 °C, so 24 °C is an approximate, adjustable starting point.

### Light

- Workplace guidance recommends about 200–500 lux for reading good-quality print, and more for small or low-contrast text. Source: CCOHS, *Lighting Ergonomics – Survey and Solutions*. <https://www.ccohs.ca/oshanswers/ergonomics/lighting/lighting_survey.html>
- An uncalibrated LDR cannot measure lux reliably: its response is nonlinear and varies between parts and light sources. The coach therefore shows **relative brightness** and lets the student set a threshold for their own desk.
- These guidelines concern visual comfort, not proven study performance.

### Presence

- The ultrasonic sensor detects that something is in front of it, not who it is or what they are doing.
- The student confirms each new study session, so a wrong detection cannot silently start a session.

## 8. Optional extra

Only after every core feature works:

- **Arithmetic challenge:** to skip a break or end a session early, the student solves a small sum, ideally entering the answer with the IR remote's number keys. For early breaks, it can replace the core same-button confirmation. It adds playful friction; the skip button must still be visibly available.
