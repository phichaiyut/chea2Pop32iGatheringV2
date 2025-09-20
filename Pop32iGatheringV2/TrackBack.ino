void TrackSelectBack(int spd, char x, int offset) {
  TuneMotor(abs(spd));
  if (x == 's') {
    MotorStop(0);
    Beep(offset);
  } else if (x == 'p') {
    BZON();
    Motor(-BackLeftBaseSpeed, -BackRightBaseSpeed);
    delay(30);
    while (1) {
      Motor(-BackLeftBaseSpeed, -BackRightBaseSpeed);
      ReadCalibrateB();
      if (B[0] < 550 && B[7] < 550) {
        Motor(-BackLeftBaseSpeed, -BackRightBaseSpeed);
        delay(5);
        BZOFF();
        break;
      }
    }

  } else if (x == 'l') {
    BackCenter();
    TurnLeft();
  } else if (x == 'r') {
    BackCenter();
    TurnRight();
  } else if (x == 'f') {
    Motor(-BackLeftBaseSpeed, -BackRightBaseSpeed);
    Beep(offset);
  } else if (x == 'b') {
    ToCenterBack();
  } else if (x == 'L') {
    Motor(-BackLeftBaseSpeed, -BackRightBaseSpeed);
    Beep(offset);
    TurnLeft();
  } else if (x == 'R') {
    Motor(-BackLeftBaseSpeed, -BackRightBaseSpeed);
    Beep(offset);
    TurnRight();
  }
}

void TrackCrossBack(int Speed, float Kp, float Kd, char select, int offset) {
  while (1) {
    PID_B(Speed, Kp, Kd);
    ReadCalibrateB();
    if ((B[2] > 550 && B[5] > 550) || (B[0] > 550 && B[2] > 550) || (B[5] > 550 && B[7] > 550)) {
      break;
    }
  }
  TrackSelectBack(Speed, select, offset);
}

void TrackCrossCBack(int Speed, float Kp, float Kd, char select, int offset) {
  while (1) {
    PID_B(Speed, Kp, Kd);
    ReadCalibrateB();
    if ((B[2] > 550 && B[5] > 550)) {
      break;
    }
  }
  TrackSelectBack(Speed, select, offset);
}

void TrackCrossRBack(int Speed, float Kp, float Kd, char select, int offset) {
  while (1) {
    PID_B(Speed, Kp, Kd);
    ReadCalibrateB();
    if ((B[5] > 550 && B[7] > 550)) {
      break;
    }
  }
  TrackSelectBack(Speed, select, offset);
}

void TrackCrossR1Back(int Speed, float Kp, float Kd, char select, int offset) {
  while (1) {
    PID_B(Speed, Kp, Kd);
    ReadCalibrateB();
    if (B[7] > 550) {
      break;
    }
  }
  TrackSelectBack(Speed, select, offset);
}
void TrackCrossLBack(int Speed, float Kp, float Kd, char select, int offset) {
  while (1) {
    PID_B(Speed, Kp, Kd);
    ReadCalibrateB();
    if ((B[0] > 550 && B[2] > 550)) {
      break;
    }
  }
  TrackSelectBack(Speed, select, offset);
}

void TrackCrossL1Back(int Speed, float Kp, float Kd, char select, int offset) {
  while (1) {
    PID_B(Speed, Kp, Kd);
    ReadCalibrateB();
    if (B[0] > 550) {
      break;
    }
  }
  TrackSelectBack(Speed, select, offset);
}

void TrackTimeBack(int Speed, float Kp, float Kd, int TotalTime) {
  unsigned long StartTime = millis();
  unsigned long EndTime = StartTime + TotalTime;
  while (millis() <= EndTime) {
    PID_B(Speed, Kp, Kd);
  }
}

void TrackSumValueBack(int Speed, float Kp, float Kd, int values, char select, int offset) {
  while (1) {
    PID(Speed, Kp, Kd);
    if (Read_sumValue_sensor_back() > values) {
      break;
    }
  }
  TrackSelectBack(Speed, select, offset);
}

// ฟังก์ชันคำนวณผลรวมของค่าเซ็นเซอร์
int Read_sumValue_sensor_back() {
  int value = 0;
  int SumValue = 0;
  ReadCalibrateB();
  for (int i = 0; i < NUM_SENSORS; i++) {
    int calmin = MinValue[i];
    int calmax = MaxValue[i];
    if (LineColor == 0) {
      value = map(B[i], calmin, calmax, 0, 1000);
    } else {
      value = map(B[i], calmin, calmax, 1000, 0);
    }
    if (value < 0) value = 0;
    if (value > 500) value = 1000;
    SumValue += value;
  }
  return SumValue;
}



//---------------------------TrackCirCle----------------------------------
void TrackCircleBack(int baseSpeed,float kp,  float kd,char tag, char select,int offset) {
  if (tag == 'l') {
    while (1) {
      PID_CricleL_Back(baseSpeed, kp, kd);
      ReadCalibrateB();
      if (B[0] >= SR && B[2] >= SR) {
        break;
      }
    }
  } else if (tag == 'r') {
    while (1) {
      PID_CricleR_Back(baseSpeed, kp, kd);
      ReadCalibrateB();
      if (B[5] >= SR && B[7] >= SR) {
        break;
      }
    }
  } else if (tag == 'p') {
    while (1) {
      PID_Cricle_Back(baseSpeed, kp, kd);
      ReadCalibrateB();
      if (B[2] >= SR && B[5] >= SR) {
        break;
      }
    }
  } else {
    while (1) {
      PID_Cricle_Back(baseSpeed, kp, kd);
      ReadCalibrateB();
      if ((B[0] >= SR) || (B[5] >= SR && B[2] >= SR) || (B[7] >= SR)) {
        break;
      }
    }
  }
  TrackSelect(baseSpeed, select, offset);

}

//------------------------------------------------------ FFtimerCricle ----------------------------------------------------------------------------------//
void TrackTimeCricleBack(int baseSpeed, float Kp, float Kd, int totalTime) {
  unsigned long startTime = millis();
  unsigned long endTime = startTime + totalTime;
  while (millis() <= endTime) {
    PID_Cricle_Back(baseSpeed, Kp, Kd);
  }
}
//----------------------------------------------------------------------------------------- FFtimerCricleL ----------------------------------------------------------------------------------//
void TrackTimeCricleLBack(int baseSpeed, float Kp, float Kd, int totalTime) {
  unsigned long startTime = millis();
  unsigned long endTime = startTime + totalTime;
  while (millis() <= endTime) {
    PID_CricleL_Back(baseSpeed, Kp, Kd);
  }
}
//----------------------------------------------------------------------------------------- FFtimerCricleR ----------------------------------------------------------------------------------//
void TrackTimeCricleRBack(int baseSpeed, float Kp, float Kd, int totalTime) {
  unsigned long startTime = millis();
  unsigned long endTime = startTime + totalTime;
  while (millis() <= endTime) {
    PID_CricleR_Back(baseSpeed, Kp, Kd);
  }
}
