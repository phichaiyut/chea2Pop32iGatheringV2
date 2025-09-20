void TrackCrossBack(int Speed, char select , int offset) {
  while (1) {
    PID_B(Speed);
    ReadCalibrateB();
    if ((B[2] > 550 && B[5] > 550) || (B[0] > 550 && B[2] > 550) || (B[5] > 550 && B[7] > 550)) {
      break;
    }
  }
  TrackSelectBack(Speed, select, offset);
}

void TrackCrossCBack(int Speed,char select , int offset) {
  while (1) {
    PID_B(Speed);
    ReadCalibrateB();
    if ((B[2] > 550 && B[5] > 550)) {
      break;
    }
  }
  TrackSelectBack(Speed, select, offset);
}

void TrackCrossRBack(int Speed,char select ,int offset) {
  while (1) {
    PID_B(Speed);
    ReadCalibrateB();
    if ((B[5] > 550 && B[7] > 550)) {
      break;
    }
  }
  TrackSelectBack(Speed, select, offset);
}

void TrackCrossR1Back(int Speed, char select , int offset) {
  while (1) {
    PID_B(Speed);
    ReadCalibrateB();
    if (B[7] > 550) {
      break;
    }
  }
  TrackSelectBack(Speed, select,offset);
}
void TrackCrossLBack(int Speed, char select , int offset) {
  while (1) {
    PID_B(Speed);
    ReadCalibrateB();
    if ((B[0] > 550 && B[2] > 550)) {
      break;
    }
  }
  TrackSelectBack(Speed, select, offset);
}

void TrackCrossL1Back(int Speed,char select , int offset) {
  while (1) {
    PID_B(Speed);
    ReadCalibrateB();
    if (B[0] > 550) {
      break;
    }
  }
  TrackSelectBack(Speed, select,offset);
}

void TrackTimeBack(int Speed, int TotalTime) {
  unsigned long StartTime = millis();
  unsigned long EndTime = StartTime + TotalTime;
  while (millis() <= EndTime) {
    PID_B(Speed);
  }
}

void TrackSumValueBack(int Speed, int values, char select, int offset) {
  while (1) {
    PID_B(Speed);
    if (Read_sumValue_sensor_back() > values) {
      break;
    }
  }
  TrackSelect(Speed, select, offset);
}

//---------------------------TrackCirCle----------------------------------
void TrackCircleBack(int baseSpeed,char tag, char select,int offset) {
  if (tag == 'l') {
    while (1) {
      PID_CricleL_Back(baseSpeed);
      ReadCalibrateB();
      if (B[0] >= SR && B[2] >= SR) {
        break;
      }
    }
  } else if (tag == 'r') {
    while (1) {
      PID_CricleR_Back(baseSpeed);
      ReadCalibrateB();
      if (B[5] >= SR && B[7] >= SR) {
        break;
      }
    }
  } else if (tag == 'p') {
    while (1) {
      PID_Cricle_Back(baseSpeed);
      ReadCalibrateB();
      if (B[2] >= SR && B[5] >= SR) {
        break;
      }
    }
  } else {
    while (1) {
      PID_Cricle_Back(baseSpeed);
      ReadCalibrateB();
      if ((B[0] >= SR) || (B[5] >= SR && B[2] >= SR) || (B[7] >= SR)) {
        break;
      }
    }
  }
  TrackSelect(baseSpeed, select, offset);

}

//------------------------------------------------------ FFtimerCricle ----------------------------------------------------------------------------------//
void TrackTimeCricleBack(int baseSpeed, int totalTime) {
  unsigned long startTime = millis();
  unsigned long endTime = startTime + totalTime;
  while (millis() <= endTime) {
    PID_Cricle_Back(baseSpeed);
  }
}
//----------------------------------------------------------------------------------------- FFtimerCricleL ----------------------------------------------------------------------------------//
void TrackTimeCricleLBack(int baseSpeed, int totalTime) {
  unsigned long startTime = millis();
  unsigned long endTime = startTime + totalTime;
  while (millis() <= endTime) {
    PID_CricleL_Back(baseSpeed);
  }
}
//----------------------------------------------------------------------------------------- FFtimerCricleR ----------------------------------------------------------------------------------//
void TrackTimeCricleRBack(int baseSpeed, int totalTime) {
  unsigned long startTime = millis();
  unsigned long endTime = startTime + totalTime;
  while (millis() <= endTime) {
    PID_CricleR_Back(baseSpeed);
  }
}
