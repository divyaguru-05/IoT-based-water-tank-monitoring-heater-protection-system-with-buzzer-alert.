# Smart IoT-Based Water Tank Monitoring & Heater Protection System

An IoT system built on **NodeMCU (ESP8266)** that monitors water tank levels in real time using an **ultrasonic sensor**, and protects a heater from running dry by automatically cutting power via a **relay module** when water levels drop too low. A buzzer/LED alert notifies when the water level is critically low.

## How it works
1. The ultrasonic sensor (HC-SR04) continuously measures the distance to the water surface inside the tank.
2. This distance is converted into a water level percentage.
3. If the level drops below a safe threshold (default: 20%):
   - The alert (buzzer/LED) turns ON
   - The relay switches OFF the heater, protecting it from dry-running damage
4. Once the tank is refilled above the threshold, the heater is allowed to run again and the alert stops.

## Hardware Used
- NodeMCU (ESP8266)
- HC-SR04 Ultrasonic Sensor
- Relay Module (for heater control)
- Buzzer/LED (for alerts)

## Wiring
| Component     | NodeMCU Pin |
|---------------|-------------|
| HC-SR04 TRIG  | D1          |
| HC-SR04 ECHO  | D2          |
| Relay IN      | D5          |
| Buzzer/LED    | D6          |

## Skills Applied
- Embedded programming (Arduino/C++)
- Sensor interfacing (ultrasonic distance sensing)
- Real-time monitoring logic
- IoT hardware safety/protection systems

## What I Learned
Building this project strengthened my understanding of sensor-based real-time monitoring, relay-based automation, and how to design simple safety mechanisms (like heater protection) into an embedded system.
