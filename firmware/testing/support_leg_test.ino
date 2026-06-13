#include <Servo.h>

static const uint8_t PIN_SUPPORT_SERVO = 5;
static const uint8_t SUPPORT_LEG_RETRACTED_ANGLE = 15;
static const uint8_t SUPPORT_LEG_DEPLOYED_ANGLE = 105;

Servo supportServo;

void setup() {
  Serial.begin(115200);
  supportServo.attach(PIN_SUPPORT_SERVO);
  supportServo.write(SUPPORT_LEG_RETRACTED_ANGLE);
  delay(1000);
  Serial.println("Support leg actuator test");
}

void loop() {
  Serial.println("Deploying support leg");
  supportServo.write(SUPPORT_LEG_DEPLOYED_ANGLE);
  delay(1500);

  Serial.println("Retracting support leg");
  supportServo.write(SUPPORT_LEG_RETRACTED_ANGLE);
  delay(2500);
}
