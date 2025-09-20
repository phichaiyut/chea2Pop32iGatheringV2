



void beginADC() {
    adc1.begin(sck, mosi, miso, ssf);
    adc2.begin(sck, mosi, miso, ssb);
}
void ReadSensorF() {
  for (int _sensor = 0; _sensor < NUM_SENSORS; _sensor++) {
    digitalWrite(ssb, HIGH);
    F[_sensor] = adc1.readADC(F_PIN[_sensor]);
  }
}

void ReadSensorB() {
  for (int _sensor = 0; _sensor < NUM_SENSORS; _sensor++) {
    digitalWrite(ssa, HIGH);
    B[_sensor] = adc2.readADC(B_PIN[_sensor]);
  }
}

void ReadSensorC() {
  for (int _sensor = 0; _sensor < 4; _sensor++) {
    C[_sensor] = analog10(C_PIN[_sensor]);
  }
}

void SensorValueF(uint16_t minF0, uint16_t minF1, uint16_t minF2, uint16_t minF3, uint16_t minF4, uint16_t minF5, uint16_t minF6, uint16_t minF7, uint16_t maxF0, uint16_t maxF1, uint16_t maxF2, uint16_t maxF3, uint16_t maxF4, uint16_t maxF5, uint16_t maxF6, uint16_t maxF7) {
  MinValue[0] = minF0;
  MinValue[1] = minF1;
  MinValue[2] = minF2;
  MinValue[3] = minF3;
  MinValue[4] = minF4;
  MinValue[5] = minF5;
  MinValue[6] = minF6;
  MinValue[7] = minF7;

  MaxValue[0] = maxF0;
  MaxValue[1] = maxF1;
  MaxValue[2] = maxF2;
  MaxValue[3] = maxF3;
  MaxValue[4] = maxF4;
  MaxValue[5] = maxF5;
  MaxValue[6] = maxF6;
  MaxValue[7] = maxF7;
}
void SensorValueB(uint16_t minB0, uint16_t minB1, uint16_t minB2, uint16_t minB3, uint16_t minB4, uint16_t minB5, uint16_t minB6, uint16_t minB7, uint16_t maxB0, uint16_t maxB1, uint16_t maxB2, uint16_t maxB3, uint16_t maxB4, uint16_t maxB5, uint16_t maxB6, uint16_t maxB7) {
  MinValueB[0] = minB0;
  MinValueB[1] = minB1;
  MinValueB[2] = minB2;
  MinValueB[3] = minB3;
  MinValueB[4] = minB4;
  MinValueB[5] = minB5;
  MinValueB[6] = minB6;
  MinValueB[7] = minB7;

  MaxValueB[0] = maxB0;
  MaxValueB[1] = maxB1;
  MaxValueB[2] = maxB2;
  MaxValueB[3] = maxB3;
  MaxValueB[4] = maxB4;
  MaxValueB[5] = maxB5;
  MaxValueB[6] = maxB6;
  MaxValueB[7] = maxB7;
}

void SensorValueC(uint16_t minC0, uint16_t minC1, uint16_t minC2, uint16_t minC3, uint16_t maxC0, uint16_t maxC1, uint16_t maxC2, uint16_t maxC3) {
  MinValueC[0] = minC0;
  MinValueC[1] = minC1;
  MinValueC[2] = minC2;
  MinValueC[3] = minC3;

  MaxValueC[0] = maxC0;
  MaxValueC[1] = maxC1;
  MaxValueC[2] = maxC2;
  MaxValueC[3] = maxC3;
}
void caribrateSensorB(int pauseTime, int samples) {
  for (int i = 0; i < NUM_SENSORS; i++) {
    MinValueB[i] = 4096;
    MaxValueB[i] = 0;
  }
  for (int startSamp = 0;  startSamp <= samples; startSamp++) {
    ReadSensorB();
    for (int i = 0; i < NUM_SENSORS; i++) {
      MinValueB[i] = (B[i] <= MinValueB[i] ? B[i] : MinValueB[i]);
      MaxValueB[i] = (B[i] >= MaxValueB[i] ? B[i] : MaxValueB[i]);
    }
    delay(pauseTime);
  }
}

void caribrateSensorC(int pauseTime, int samples) {
  for (int i = 0; i < 2; i++) {
    MinValueC[i] = 4096;
    MaxValueC[i] = 0;
  }
  for (int startSamp = 0;  startSamp <= samples; startSamp++) {
    ReadSensorC();
    for (int i = 0; i < 4; i++) {
      MinValueC[i] = (C[i] <= MinValueC[i] ? C[i] : MinValueC[i]);
      MaxValueC[i] = (C[i] >= MaxValueC[i] ? C[i] : MaxValueC[i]);
    }
    delay(pauseTime);
  }
}
