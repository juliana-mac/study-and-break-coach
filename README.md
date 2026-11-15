Tier 2: (max. 20/20)

## Concept
**A screen time and break coach:** 
A small desk device for students that tracks focus sessions, checks desk presence and room brightness, shows focus or break status, and gives a break reminder. You’ll start and stop the sessions with the IR remote. (No tracks computer screen use.)

## Parts list: 

| Part                          | Quantity | Functionality                                                                                                                                                 |
| ----------------------------- | -------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Arduino Uno R3                | 1        | It read the inputs, controls the LED and buzzer, and sends data to Node-RED over USB.                                                                         |
| Ultrasonic sensor             | 1        | It measures distance. Pointed toward the chair, it can help show whether someone is near the desk. It detects an object nearby; it doesn't identify a person. |
| Photoresistors (LDR)          | 1 each   | It measures how bright the study area is. It also gives an analog reading to show both raw and converted.                                                     |
| IR Receiver module and remote |          | The remote can send and start or stop commands to the Arduino. It also gives a third input component.                                                         |
| RGB LED                       | 1        | It gives a visual focus or break status.                                                                                                                      |
| Active buzzer                 | 1        | It gives an audible break reminder.                                                                                                                           |
| Resistors                     |          | One helps the Arduino read the LDR's changing resistance as a voltage. Others limit current through the LED to protect it.                                    |
| Breadboard                    | 1        | Let connect the parts without soldering.                                                                                                                      |
| Jumper wires                  |          | Let connect the parts without soldering.                                                                                                                      |
| USB cable                     |          | The USB cable connects the Uno to the laptop.                                                                                                                 |
| Laptop                        |          | Runs Arduino software and Node-RED, which displays the data and calculates statistics.                                                                        |



