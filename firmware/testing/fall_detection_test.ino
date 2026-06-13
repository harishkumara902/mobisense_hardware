struct TestFrame {
  float accelG;
  float gyroDps;
  float tiltDeg;
  int fsrRaw;
};

static const float FALL_IMPACT_ACCEL_G = 2.60f;
static const float FALL_TILT_ANGLE_DEG = 55.0f;
static const float FALL_GYRO_DPS = 260.0f;
static const int FSR_LOW_SUPPORT_THRESHOLD = 450;

TestFrame frames[] = {
    {1.0f, 4.0f, 5.0f, 1800},
    {1.2f, 80.0f, 20.0f, 1700},
    {1.4f, 180.0f, 38.0f, 900},
    {2.9f, 310.0f, 70.0f, 120},
};

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("Fall detection threshold test");
}

void loop() {
  for (uint8_t i = 0; i < sizeof(frames) / sizeof(frames[0]); i++) {
    bool impact = frames[i].accelG >= FALL_IMPACT_ACCEL_G || frames[i].gyroDps >= FALL_GYRO_DPS;
    bool riskyTilt = frames[i].tiltDeg >= FALL_TILT_ANGLE_DEG;
    bool supportLost = frames[i].fsrRaw < FSR_LOW_SUPPORT_THRESHOLD;

    Serial.print("frame=");
    Serial.print(i);
    Serial.print(", impact=");
    Serial.print(impact);
    Serial.print(", risky_tilt=");
    Serial.print(riskyTilt);
    Serial.print(", support_lost=");
    Serial.print(supportLost);
    Serial.print(", fall_candidate=");
    Serial.println(impact && (riskyTilt || supportLost));

    delay(1000);
  }
}
