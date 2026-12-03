# WiFi-Synced Clock & Study Timer

1. This project displays the current date and time on a 16x2 LCD, along with a countdown of days left for a target exam.
2. It also has a study timer on the second line of the display, which shows how long I have studied.
3. The NodeMCU connects to WiFi, fetches the real-time date and time, and sends it to the Arduino Uno over UART serial communication.
4. The Arduino Uno drives the 16x2 LCD and handles the timer logic.
5. Two push buttons control the timer: one starts/stops it, and the other resets it.

Components: Arduino Uno, NodeMCU, 16x2 LCD, push buttons, breadboard, jumper wires.
