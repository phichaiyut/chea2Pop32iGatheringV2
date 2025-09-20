

void TrackSelect(int spd, char x, int offset) {
  TuneMotor(abs(spd));
  if (x == 's') {
    MotorStop(0);
    Beep(offset);
  } else if (x == 'p') {
    BZON();
    Motor(LeftBaseSpeed, RightBaseSpeed);
    delay(30);
    while (1) {
      Motor(LeftBaseSpeed, RightBaseSpeed);
      ReadCalibrateF();
      if (F[0] < 550 && F[7] < 550) {
        Motor(LeftBaseSpeed, RightBaseSpeed);
        delay(5);
        BZOFF();
        break;
      }
    }

  } else if (x == 'l') {
    ToCenterFL();
    TurnLeft();
  } else if (x == 'r') {
    ToCenterFR();
    TurnRight();
  } else if (x == 'f') {
    Motor(LeftBaseSpeed, RightBaseSpeed);
    Beep(offset);
  } else if (x == 'b') {
    ToCenterBack();
  }
  else if (x == 'L') {
    Motor(LeftBaseSpeed, RightBaseSpeed);
    Beep(offset);
    TurnLeft();
  } else if (x == 'R') {
    Motor(LeftBaseSpeed, RightBaseSpeed);
    Beep(offset);
    TurnRight();
  }
}

void TrackCross(int Speed, float Kp, float Kd, char select, int offset) {
  while (1) {
    PID(Speed, Kp, Kd);
    ReadCalibrateF();
    if ((F[2] > 550 && F[5] > 550) || (F[0] > 550 && F[2] > 550) || (F[5] > 550 && F[7] > 550)) {
      break;
    }
  }
  TrackSelect(Speed, select, offset);
}

void TrackCrossC(int Speed, float Kp, float Kd, char select, int offset) {
  while (1) {
    PID(Speed, Kp, Kd);
    ReadCalibrateF();
    if ((F[2] > 550 && F[5] > 550)) {
      break;
    }
  }
  TrackSelect(Speed, select, offset);
}

void TrackCrossR(int Speed, float Kp, float Kd, char select, int offset) {
  while (1) {
    PID(Speed, Kp, Kd);
    ReadCalibrateF();
    if ((F[5] > 550 && F[7] > 550)) {
      break;
    }
  }
  TrackSelect(Speed, select, offset);
}
void TrackCrossR1(int Speed, float Kp, float Kd, char select, int offset) {
  while (1) {
    PID(Speed, Kp, Kd);
    ReadCalibrateF();
    if (F[7] > 550) {
      break;
    }
  }
  TrackSelect(Speed, select, offset);
}
void TrackCrossL(int Speed, float Kp, float Kd, char select, int offset) {
  while (1) {
    PID(Speed, Kp, Kd);
    ReadCalibrateF();
    if ((F[0] > 550 && F[2] > 550)) {
      break;
    }
  }
  TrackSelect(Speed, select, offset);
}

void TrackCrossL1(int Speed, float Kp, float Kd, char select, int offset) {
  while (1) {
    PID(Speed, Kp, Kd);
    ReadCalibrateF();
    if (F[0] > 550 ) {
      break;
    }
  }
  TrackSelect(Speed, select, offset);
}

void TrackDistance(int Speed, float Kp, float Kd) {
  while (1) {
    PID(Speed, Kp, Kd);
    ReadCalibrateF();
    if (analogRead(8) < 550) {
      MotorStop();
      Beep(50);
      break;
    }
  }
}
void TrackDistanceObstacleDetection(int Speed, float Kp, float Kd) {
  while (1) {
    PID(Speed, Kp, Kd);
    ReadCalibrateF();

    // ตรวจสอบเซ็นเซอร์ที่ตำแหน่ง 9 เพื่อตรวจจับสิ่งกีดขวาง
    if (analogRead(8) < 550) {
      MotorStop();  // หยุดมอเตอร์ทั้งหมด
      Beep(50);     // สัญญาณเสียงแจ้งเตือน

      // รอจนกว่าสิ่งกีดขวางจะถูกเอาออก
      while (analogRead(8) < 550) {
        delay(100);  // รอเป็นระยะเวลาสั้น ๆ แล้วตรวจสอบอีกครั้ง
      }
    }
  }
}

void TrackTime(int Speed, float Kp, float Kd, int TotalTime) {
  unsigned long StartTime = millis();
  unsigned long EndTime = StartTime + TotalTime;
  while (millis() <= EndTime) {
    PID(Speed, Kp, Kd);
  }
}


// ฟังก์ชันTrack ตามผลรวมของค่าเซ็นเซอร์
void TrackSumValue(int Speed, float Kp, float Kd, int values, char select, int offset) {
  while (1) {
    PID(Speed, Kp, Kd);
    if (Read_sumValue_sensor() > values) {
      break;
    }
  }
  TrackSelect(Speed, select, offset);
}

// ฟังก์ชันคำนวณผลรวมของค่าเซ็นเซอร์
int Read_sumValue_sensor() {
  int value = 0;
  int SumValue = 0;
  ReadCalibrateF();
  for (int i = 0; i < NUM_SENSORS; i++) {
    int calmin = MinValue[i];
    int calmax = MaxValue[i];
    if (LineColor == 0) {
      value = map(F[i], calmin, calmax, 0, 1000);
    } else {
      value = map(F[i], calmin, calmax, 1000, 0);
    }
    if (value < 0) value = 0;
    if (value > 500) value = 1000;
    SumValue += value;
  }
  return SumValue;
}

//---------------------------TrackCirCle----------------------------------
void TrackCircle(int baseSpeed,float kp,  float kd,char tag, char select,int offset) {
  if (tag == 'l') {
    while (1) {
      PID_CricleL(baseSpeed, kp, kd);
      ReadCalibrateF();
      if (F[0] >= SR && F[2] >= SR) {
        break;
      }
    }
  } else if (tag == 'r') {
    while (1) {
      PID_CricleR(baseSpeed, kp, kd);
      ReadCalibrateF();
      if (F[5] >= SR && F[7] >= SR) {
        break;
      }
    }
  } else if (tag == 'p') {
    while (1) {
      PID_Cricle(baseSpeed, kp, kd);
      ReadCalibrateF();
      if (F[2] >= SR && F[5] >= SR) {
        break;
      }
    }
  } else {
    while (1) {
      PID_Cricle(baseSpeed, kp, kd);
      ReadCalibrateF();
      if ((F[0] >= SR) || (F[5] >= SR && F[2] >= SR) || (F[7] >= SR)) {
        break;
      }
    }
  }
  TrackSelect(baseSpeed, select, offset);

}

//------------------------------------------------------ FFtimerCricle ----------------------------------------------------------------------------------//
void TrackTimeCricle(int baseSpeed, float Kp, float Kd, int totalTime) {
  unsigned long startTime = millis();
  unsigned long endTime = startTime + totalTime;
  while (millis() <= endTime) {
    PID_Cricle(baseSpeed, Kp, Kd);
  }
}
//----------------------------------------------------------------------------------------- FFtimerCricleL ----------------------------------------------------------------------------------//
void TrackTimeCricleL(int baseSpeed, float Kp, float Kd, int totalTime) {
  unsigned long startTime = millis();
  unsigned long endTime = startTime + totalTime;
  while (millis() <= endTime) {
    PID_CricleL(baseSpeed, Kp, Kd);
  }
}
//----------------------------------------------------------------------------------------- FFtimerCricleR ----------------------------------------------------------------------------------//
void TrackTimeCricleR(int baseSpeed, float Kp, float Kd, int totalTime) {
  unsigned long startTime = millis();
  unsigned long endTime = startTime + totalTime;
  while (millis() <= endTime) {
    PID_CricleR(baseSpeed, Kp, Kd);
  }
}