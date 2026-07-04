/*
  Smart IoT-Based Water Tank Monitoring & Heater Protection System
  ------------------------------------------------------------------
  Board: NodeMCU (ESP8266)
  Sensor: Ultrasonic Sensor (HC-SR04) - measures water level in the tank
  Output: Relay Module (controls the heater), Buzzer/LED (low water alert)

  How it works:
  1. The ultrasonic sensor measures the distance from the sensor to the
     water surface. This tells us how much water is left in the tank.
  2. If the water level drops below a safe threshold, the buzzer/LED
     turns ON as an alert, AND the relay switches OFF the heater
     (heater protection - prevents heater from running dry, which can
     damage it or cause a fire hazard).
  3. Once water level is refilled above the safe threshold, the heater
     is allowed to turn back ON and the alert stops.

  Wiring:
  - HC-SR04 TRIG -> D1 (GPIO5)
  - HC-SR04 ECHO -> D2 (GPIO4)
  - Relay IN     -> D5 (GPIO14)
  - Buzzer/LED   -> D6 (GPIO12)
*/

#define TRIG_PIN D1
#define ECHO_PIN D2
#define RELAY_PIN D5
#define ALERT_PIN D6

// ---- Tank configuration (adjust based on your tank's height in cm) ----
const int TANK_HEIGHT_CM = 100;      // total height of tank
const int LOW_WATER_THRESHOLD = 20;  // if water level (%) drops below this, trigger alert + cut heater

void setup() {
  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(ALERT_PIN, OUTPUT);

  digitalWrite(RELAY_PIN, HIGH);  // Heater ON by default (relay logic depends on your module; HIGH = ON here)
  digitalWrite(ALERT_PIN, LOW);   // Alert OFF by default

  Serial.println("System initialized. Monitoring water tank...");
}

void loop() {
  int waterLevelPercent = getWaterLevelPercent();

  Serial.print("Water Level: ");
  Serial.print(waterLevelPercent);
  Serial.println("%");

  if (waterLevelPercent < LOW_WATER_THRESHOLD) {
    // Water too low -> trigger alert and protect heater by switching it off
    digitalWrite(ALERT_PIN, HIGH);
    digitalWrite(RELAY_PIN, LOW);
    Serial.println("ALERT: Water level LOW! Heater turned OFF for protection.");
  } else {
    // Water level is safe -> alert off, heater allowed to run
    digitalWrite(ALERT_PIN, LOW);
    digitalWrite(RELAY_PIN, HIGH);
  }

  delay(2000); // check every 2 seconds
}

// Reads the ultrasonic sensor and converts distance into a water level percentage
int getWaterLevelPercent() {
  // Send a 10-microsecond pulse to trigger the sensor
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Measure how long the echo pulse lasts (in microseconds)
  long duration = pulseIn(ECHO_PIN, HIGH);

  // Convert duration to distance in cm (speed of sound = 0.034 cm/us, divide by 2 for round trip)
  float distanceCm = duration * 0.034 / 2;

  // Distance from sensor = empty space above water
  // Water level = tank height - empty space
  float waterLevelCm = TANK_HEIGHT_CM - distanceCm;
  if (waterLevelCm < 0) waterLevelCm = 0;
  if (waterLevelCm > TANK_HEIGHT_CM) waterLevelCm = TANK_HEIGHT_CM;

  int levelPercent = (waterLevelCm / TANK_HEIGHT_CM) * 100;
  return levelPercent;
}
