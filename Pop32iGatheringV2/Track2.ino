void TrackCross(int Speed,char select,int offset) {
  while (1) {
    PID(Speed);
    ReadCalibrateF();
    if ((F[2] > 550 && F[5] > 550) || (F[0] > 550 && F[2] > 550) || (F[5] > 550 && F[7] > 550)) {
      break;
    }
  }
  TrackSelect(Speed, select, offset);
}

void TrackCrossC(int Speed, char select,int offset) {
  while (1) {
    PID(Speed);
    ReadCalibrateF();
    if ((F[2] > 550 && F[5] > 550)) {
      break;
    }
  }
  TrackSelect(Speed, select,offset);
}

void TrackCrossR(int Speed, char select,int offset) {
  while (1) {
    PID(Speed);
    ReadCalibrateF();
    if ((F[5] > 550 && F[7] > 550)) {
      break;
    }
  }
  TrackSelect(Speed, select,offset);
}
void TrackCrossR1(int Speed, char select,int offset) {
  while (1) {
    PID(Speed);
    ReadCalibrateF();
    if ( F[7] > 550) {
      break;
    }
  }
  TrackSelect(Speed, select,offset);
}

void TrackCrossL(int Speed,char select, int offset) {
  while (1) {
    PID(Speed);
    ReadCalibrateF();
    if ((F[0] > 550 && F[2] > 550)) {
      break;
    }
  }
  TrackSelect(Speed, select, offset);
}
void TrackCrossL1(int Speed,char select, int offset) {
  while (1) {
    PID(Speed);
    ReadCalibrateF();
    if (F[0] > 550 ) {
      break;
    }
  }
  TrackSelect(Speed, select, offset);
}

void TrackDistance(int Speed) {
  while (1) {
    PID(Speed);
    ReadCalibrateF();
    if (analogRead(8) < 550) {
      MotorStop();
      Beep(50);
      break;
    }
  }
}
void TrackDistanceObstacleDetection(int Speed) {
  while (1) {
    PID(Speed);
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

void TrackTime(int Speed, int TotalTime) {
  unsigned long StartTime = millis();
  unsigned long EndTime = StartTime + TotalTime;
  while (millis() <= EndTime) {
    PID(Speed);
  }
}
void TrackCircle(int baseSpeed, char tag, char select,int offset) {
  if (tag == 'l') {
    while (1) {
      PID_CricleL(baseSpeed);
      ReadCalibrateF();
      if (F[0] >= SR && F[1] >= SR) {
        break;
      }
    }
  } else if (tag == 'r') {
    while (1) {
      PID_CricleR(baseSpeed);
      ReadCalibrateF();
      if (F[6] >= SR && F[7] >= SR) {
        break;
      }
    }
  } else if (tag == 'p') {
    while (1) {
      PID_Cricle(baseSpeed);
      ReadCalibrateF();
      if (F[2] >= SR && F[5] >= SR) {
        break;
      }
    }
  } else {
    while (1) {
      PID_Cricle(baseSpeed);
      ReadCalibrateF();
      if ((F[0] >= SR) || (F[5] >= SR && F[2] >= SR) || (F[7] >= SR)) {
        break;
      }
    }
  }
  TrackSelect(baseSpeed, select, offset);

}

// ฟังก์ชันTrack ตามผลรวมของค่าเซ็นเซอร์
void TrackSumValue(int Speed, int values, char select,int offset) {
  while (1) {
    PID(Speed);
    if (Read_sumValue_sensor() > values) {
      break;
    }
  }
  TrackSelect(Speed, select, offset);
}

//----------------------------------------------------------------------------------------- FFtimerCricle ----------------------------------------------------------------------------------//
void TrackTimeCricle(int baseSpeed, int totalTime) {
  unsigned long startTime = millis();
  unsigned long endTime = startTime + totalTime;
  while (millis() <= endTime) {
    PID_Cricle(baseSpeed);
  }
}
//----------------------------------------------------------------------------------------- FFtimerCricleL ----------------------------------------------------------------------------------//
void TrackTimeCricleL(int baseSpeed,  int totalTime) {
  unsigned long startTime = millis();
  unsigned long endTime = startTime + totalTime;
  while (millis() <= endTime) {
    PID_CricleL(baseSpeed);
  }
}
//----------------------------------------------------------------------------------------- FFtimerCricleR ----------------------------------------------------------------------------------//
void TrackTimeCricleR(int baseSpeed, int totalTime) {
  unsigned long startTime = millis();
  unsigned long endTime = startTime + totalTime;
  while (millis() <= endTime) {
    PID_CricleR(baseSpeed);
  }
}