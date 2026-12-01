#include <Servo.h>

#define GAS_SENSOR_PIN A0
#define BUZZER_PIN 8
#define FAN_PIN 7
#define SERVO_PIN 9

#define GAS_THRESHOLD 400

#define VALVE_OPEN   0
#define VALVE_CLOSED 180  // 180 degrees

Servo regulator;

void setup() {
  Serial.begin(9600);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(FAN_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(FAN_PIN, LOW);
  regulator.attach(SERVO_PIN);
  regulator.write(VALVE_OPEN);
  Serial.println("System Ready!");
  delay(3000);
}

void loop() {
  int gasValue = analogRead(GAS_SENSOR_PIN);
  Serial.print("Gas Level: ");
  Serial.println(gasValue);

  if (gasValue > GAS_THRESHOLD) {
    Serial.println("!! GAS LEAK DETECTED !!");
    regulator.write(VALVE_CLOSED);
    digitalWrite(FAN_PIN, HIGH);
    digitalWrite(BUZZER_PIN, HIGH);

    while (analogRead(GAS_SENSOR_PIN) > GAS_THRESHOLD) {
      digitalWrite(BUZZER_PIN, HIGH);
      Serial.print("Gas still present! Level: ");
      Serial.println(analogRead(GAS_SENSOR_PIN));
      delay(500);
    }

    Serial.println("Gas cleared!");
    delay(5000);
    regulator.write(VALVE_OPEN);
    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(FAN_PIN, LOW);
    Serial.println("System back to NORMAL");

  } else {
    regulator.write(VALVE_OPEN);
    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(FAN_PIN, LOW);
    Serial.println("Status: SAFE");
  }
  delay(500);
}
