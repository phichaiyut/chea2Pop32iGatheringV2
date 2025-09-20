uint8_t F_PIN[NUM_SENSORS] = { 0, 1, 2, 3, 4, 5, 6, 7 };
int F[NUM_SENSORS];
int F_REF[NUM_SENSORS];

uint8_t B_PIN[NUM_SENSORS] = { 7, 6, 5, 4, 3, 2, 1, 0 };
int B[NUM_SENSORS];
int B_REF[NUM_SENSORS];

uint8_t C_PIN[4] = { 5, 6, 7, 8 };
int C[4];
int C_REF[4];

void CaliberateRobotSensor() {
  // Calibrate ตามปกติ
  Serial.println("Press OK to start calibrate Front Sensor");
  Wait_sw_ok_press();
  Serial.println("Calibrating Front Sensor");
  beep(1);
  delay(500);
  CalibrateSensor(20, 200);
  beep(1);
  delay(500);
  Serial.println("Finish Front Sensor Calibration");
  Serial.println();

  Serial.println("Press OK to start calibrate Sensor C (8 sensors)");
  Wait_sw_ok_press();
  Serial.println("Calibrating Sensor C");
  beep(1);
  delay(500);
  CalibrateSensorC(20, 200);
  beep(1);
  delay(500);
  Serial.println("Finish Sensor C Calibration");
  Serial.println();

  Serial.println("Press OK to start calibrate Sensor B (16 sensors)");
  Wait_sw_ok_press();
  Serial.println("Calibrating Sensor B");
  beep(1);
  delay(500);
  CalibrateSensorB(20, 200);
  beep(1);
  delay(500);
  Serial.println("Finish Sensor B Calibration");
  Serial.println();

  // โชว์ค่า Min ของแต่ละ sensor group ตาม format ที่ต้องการ
  Serial.print("SensorValueF(");
  for (int i = 0; i < NUM_SENSORS; i++) {
    Serial.print(MinValue[i]);
    if (i < NUM_SENSORS - 1) Serial.print(", ");
  }
  Serial.println(");");

  Serial.print("SensorValueC(");
  for (int i = 0; i < 8; i++) {
    Serial.print(MinValueC[i]);
    if (i < 7) Serial.print(", ");
  }
  Serial.println(");");

  Serial.print("SensorValueB(");
  for (int i = 0; i < 16; i++) {
    Serial.print(MinValueB[i]);
    if (i < 15) Serial.print(", ");
  }
  Serial.println(");");

  // รอค้างที่นี่
  while (1);
}



void CalibrateSensor(int pauseTime, int samples) {
  for (int i = 0; i < NUM_SENSORS; i++) {
    MinValue[i] = 4095;
    MaxValue[i] = 0;
  }
  for (int startSamp = 0; startSamp <= samples; startSamp++) {
    ReadSensorF();
    for (int i = 0; i < NUM_SENSORS; i++) {
      MinValue[i] = (F[i] <= MinValue[i] ? F[i]  : MinValue[i]);
      MaxValue[i] = (F[i]  >= MaxValue[i] ? F[i]  : MaxValue[i]);
    }
    delay(pauseTime);
  }
  for (int i = 0; i < NUM_SENSORS; i++) {
    MinValue[i] += 80;
    MaxValue[i] -= 320;
  }
  beep(1);
}

void CalibrateSensorB(int pauseTime, int samples) {
  for (int i = 0; i < NUM_SENSORS; i++) {
    MinValueB[i] = 4095;
    MaxValueB[i] = 0;
  }
  for (int startSamp = 0; startSamp <= samples; startSamp++) {
    ReadSensorB();
    for (int i = 0; i < NUM_SENSORS; i++) {
      MinValueB[i] = (B[i] <= MinValueB[i] ? B[i]  : MinValueB[i]);
      MaxValueB[i] = (B[i]  >= MaxValueB[i] ? B[i]  : MaxValueB[i]);
    }
    delay(pauseTime);
  }
  for (int i = 0; i < NUM_SENSORS; i++) {
    MinValueB[i] += 80;
    MaxValueB[i] -= 320;
  }
  beep(1);
}

void CalibrateSensorC(int pauseTime, int samples) {
  for (int i = 0; i < 4; i++) {
    MinValueC[i] = 4095;
    MaxValueC[i] = 0;
  }
  for (int startSamp = 0; startSamp <= samples; startSamp++) {
    ReadSensorC();
    for (int i = 0; i < 4; i++) {
      MinValueC[i] = (C[i] <= MinValueC[i] ? C[i]  : MinValueC[i]);
      MaxValueC[i] = (C[i]  >= MaxValueC[i] ? C[i]  : MaxValueC[i]);
    }
    delay(pauseTime);
  }
  for (int i = 0; i < 4; i++) {
    MinValueC[i] += 80;
    MaxValueC[i] -= 320;
  }
  beep(1);
}

void SerialSensor() {
  while (1) {
    //ReadSensor();
    for (int _serialF = 0; _serialF < NUM_SENSORS; _serialF++) {
      Serial.print(analog(_serialF));
      Serial.print("\t");
    }
    Serial.println("");
    delay(50);
    if (SW_OK() == 1) {
      beep(1);
      break;
    }
  }
}
void SerialCalibrate() {
  while (1) {
    ReadCalibrateF();
    for (int _serialF = 0; _serialF < NUM_SENSORS; _serialF++) {
      Serial.print(F[_serialF]);
      Serial.print("\t");
    }
    Serial.println("");
    delay(100);
    if (SW_OK() == 1) {
      beep(1);
      break;
    }
  }
}