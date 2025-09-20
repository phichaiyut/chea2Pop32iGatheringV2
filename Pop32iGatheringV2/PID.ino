int MaxSpeed = 255;
int MinSpeed = -0;
int ModePidStatus = 0;

void MODEPidStatus(int Mod, int max, int min) {
  ModePidStatus = Mod;
  MaxMinSpeed(max, min);
}

void MaxMinSpeed(int max, int min) {
  MaxSpeed = max;
  MinSpeed = min;
}

void ReadCalibrateF() {
  if (LineColor == 0) {
    ReadSensorF();
    for (int i = 0; i < NUM_SENSORS; i++) {
      unsigned int calmin, calmax;
      int x = 0;
      calmin = MinValue[i];
      calmax = MaxValue[i];
      x = map(F[i], calmin, calmax, 0, 1000);
      if (x < 0) x = 0;
      if (x > 500) x = 1000;
      F[i] = x;
    }
  } else {
    ReadSensorF();
    for (int i = 0; i < NUM_SENSORS; i++) {
      unsigned int calmin, calmax;
      int x = 0;
      calmin = MinValue[i];
      calmax = MaxValue[i];
      x = map(F[i], calmin, calmax, 1000, 0);
      // x = 800 - x;
      if (x < 0) x = 0;
      if (x > 500) x = 1000;
      F[i] = x;
    }
  }
}

void ReadCalibrateC() {
  if (LineColor == 0) {
    ReadSensorC();
    for (int i = 0; i < 4; i++) {
      unsigned int calmin, calmax;
      int x = 0;
      calmin = MinValueC[i];
      calmax = MaxValueC[i];
      x = map(C[i], calmin, calmax, 0, 1000);
      if (x < 0) x = 0;
      if (x > 500) x = 1000;
     C[i] = x;
    }
  } else {
    ReadSensorC();
    for (int i = 0; i < 4; i++) {
      unsigned int calmin, calmax;
      int x = 0;
      calmin = MinValueC[i];
      calmax = MaxValueC[i];
      x = map(C[i], calmin, calmax, 1000, 0);
      // x = 800 - x;
      if (x < 0) x = 0;
      if (x > 500) x = 1000;
      C[i] = x;
    }
  }
}

void ReadCalibrateB() {
  if (LineColor == 0) {
    ReadSensorB();
    for (int i = 0; i < NUM_SENSORS; i++) {
      unsigned int calmin, calmax;
      int x = 0;
      calmin = MinValueB[i];
      calmax = MaxValueB[i];
      x = map(B[i], calmin, calmax, 0, 1000);
      if (x < 0) x = 0;
      if (x > 500) x = 1000;
      B[i] = x;
    }
  } else {
    ReadSensorB();
    for (int i = 0; i < NUM_SENSORS; i++) {
      unsigned int calmin, calmax;
      int x = 0;
      calmin = MinValueB[i];
      calmax = MaxValueB[i];
      x = map(B[i], calmin, calmax, 1000, 0);
      // x = 800 - x;
      if (x < 0) x = 0;
      if (x > 500) x = 1000;
      B[i] = x;
    }
  }
}
int readPositionF(int Track, int noise) {
  unsigned char i, online = 0;
  unsigned long avg = 0;
  unsigned int sum = 0;
  static int last_value = 0;
  ReadCalibrateF();
  for (i = 0; i < NUM_SENSORS; i++) {
    int values = F[i];
    if (values > Track) {
      online = 1;
    }
    if (values > noise) {
      avg += (long)(values) * (i * 1000);
      sum += values;
    }
  }
  if (!online) {
    if (last_value < (NUM_SENSORS - 1) * 1000 / 2) {
      return 0;
    } else {
      return (NUM_SENSORS - 1) * 1000;
    }
  }
  last_value = avg / sum;
  return last_value;
}

int readPositionB(int Track, int noise) {
  unsigned char i, online = 0;
  unsigned long avg = 0;
  unsigned int sum = 0;
  static int last_value = 0;
  ReadCalibrateB();
  for (i = 0; i < NUM_SENSORS; i++) {
    int values = B[i];
    if (values > Track) {
      online = 1;
    }
    if (values > noise) {
      avg += (long)(values) * (i * 1000);
      sum += values;
    }
  }
  if (!online) {
    if (last_value < (NUM_SENSORS - 1) * 1000 / 2) {
      return 0;
    } else {
      return (NUM_SENSORS - 1) * 1000;
    }
  }
  last_value = avg / sum;
  return last_value;
}

void PID(int Speed, float Kp, float Kd) {
  TuneMotor(Speed);
  int Pos = readPositionF(300, 50);
  int Error = Pos - ((NUM_SENSORS - 1) * 1000 / 2);
  int PID_Value = ((Kp / 1000) * Error) + ((Kd / 100) * (Error - LastError));
  LastError = Error;
  int LeftPower = LeftBaseSpeed + PID_Value;
  int RightPower = RightBaseSpeed - PID_Value;
  if (ModePidStatus == 0) {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < 0) LeftPower = MinSpeed;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < 0) RightPower = MinSpeed;
  } else if (ModePidStatus == 1) {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < MinSpeed) LeftPower = MinSpeed;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < MinSpeed) RightPower = MinSpeed;
  } else if (ModePidStatus == 2) {
    if (LeftPower > LeftBaseSpeed) LeftPower = LeftBaseSpeed;
    if (LeftPower < -LeftBaseSpeed) LeftPower = -LeftBaseSpeed;
    if (RightPower > RightBaseSpeed) RightPower = RightBaseSpeed;
    if (RightPower < -RightBaseSpeed) RightPower = -RightBaseSpeed;
  } else {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < 0) LeftPower = 0;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < 0) RightPower = 0;
  }
  Motor(LeftPower, RightPower);
}

void PID_B(int Speed, float Kp, float Kd) {
  TuneMotor(Speed);
  int Pos = readPositionB(300, 50);
  int Error = Pos - ((NUM_SENSORS - 1) * 1000 / 2);
  int PID_Value = ((Kp / 1000) * Error) + ((Kd / 100) * (Error - LastErrorB));
  LastErrorB = Error;
  int LeftPower = BackLeftBaseSpeed + PID_Value;
  int RightPower = BackRightBaseSpeed - PID_Value;
  if (ModePidStatus == 0) {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < 0) LeftPower = MinSpeed;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < 0) RightPower = MinSpeed;
  } else if (ModePidStatus == 1) {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < MinSpeed) LeftPower = MinSpeed;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < MinSpeed) RightPower = MinSpeed;
  } else if (ModePidStatus == 2) {
    if (LeftPower > BackLeftBaseSpeed) LeftPower = BackLeftBaseSpeed;
    if (LeftPower < -BackLeftBaseSpeed) LeftPower = -BackLeftBaseSpeed;
    if (RightPower > BackRightBaseSpeed) RightPower = BackRightBaseSpeed;
    if (RightPower < -BackRightBaseSpeed) RightPower = -BackRightBaseSpeed;
  } else {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < 0) LeftPower = 0;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < 0) RightPower = 0;
  }
  Motor(-LeftPower, -RightPower);
}

void PID(int Speed) {
  TuneMotor(Speed);
  int Pos = readPositionF(300, 50);
  int Error = Pos - ((NUM_SENSORS - 1) * 1000 / 2);
  int PID_Value = ((PID_Kp / 1000) * Error) + ((PID_Kd / 100) * (Error - LastError));
  LastError = Error;
  int LeftPower = LeftBaseSpeed + PID_Value;
  int RightPower = RightBaseSpeed - PID_Value;
  if (ModePidStatus == 0) {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < 0) LeftPower = MinSpeed;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < 0) RightPower = MinSpeed;
  } else if (ModePidStatus == 1) {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < MinSpeed) LeftPower = MinSpeed;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < MinSpeed) RightPower = MinSpeed;
  } else if (ModePidStatus == 2) {
    if (LeftPower > LeftBaseSpeed) LeftPower = LeftBaseSpeed;
    if (LeftPower < -LeftBaseSpeed) LeftPower = -LeftBaseSpeed;
    if (RightPower > RightBaseSpeed) RightPower = RightBaseSpeed;
    if (RightPower < -RightBaseSpeed) RightPower = -RightBaseSpeed;
  } else {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < 0) LeftPower = 0;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < 0) RightPower = 0;
  }
  Motor(LeftPower, RightPower);
}

void PID_B(int Speed) {
  TuneMotor(Speed);
  int Pos = readPositionB(300, 50);
  int Error = Pos - ((NUM_SENSORS - 1) * 1000 / 2);
  int PID_Value = ((PID_Kp_Back / 1000) * Error) + ((PID_Kd_Back / 100) * (Error - LastErrorB));
  LastErrorB = Error;
  int LeftPower = BackLeftBaseSpeed + PID_Value;
  int RightPower = BackRightBaseSpeed - PID_Value;
  if (ModePidStatus == 0) {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < 0) LeftPower = MinSpeed;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < 0) RightPower = MinSpeed;
  } else if (ModePidStatus == 1) {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < MinSpeed) LeftPower = MinSpeed;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < MinSpeed) RightPower = MinSpeed;
  } else if (ModePidStatus == 2) {
    if (LeftPower > BackLeftBaseSpeed) LeftPower = BackLeftBaseSpeed;
    if (LeftPower < -BackLeftBaseSpeed) LeftPower = -BackLeftBaseSpeed;
    if (RightPower > BackRightBaseSpeed) RightPower = BackRightBaseSpeed;
    if (RightPower < -BackRightBaseSpeed) RightPower = -BackRightBaseSpeed;
  } else {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < 0) LeftPower = 0;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < 0) RightPower = 0;
  }
  Motor(-LeftPower, -RightPower);
}

void TracPID(int Speed, float Kp, float Kd) {
  TuneMotor(Speed);
  int PID_Value = (Kp * Error) + (Kd * (Error - PreError_Degree));
  int LeftPower = LeftBaseSpeed + PID_Value;
  int RightPower = RightBaseSpeed - PID_Value;
  if (ModePidStatus == 0) {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < 0) LeftPower = MinSpeed;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < 0) RightPower = MinSpeed;
  } else if (ModePidStatus == 1) {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < MinSpeed) LeftPower = MinSpeed;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < MinSpeed) RightPower = MinSpeed;
  } else if (ModePidStatus == 2) {
    if (LeftPower > LeftBaseSpeed) LeftPower = LeftBaseSpeed;
    if (LeftPower < -LeftBaseSpeed) LeftPower = -LeftBaseSpeed;
    if (RightPower > RightBaseSpeed) RightPower = RightBaseSpeed;
    if (RightPower < -RightBaseSpeed) RightPower = -RightBaseSpeed;
  } else {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < 0) LeftPower = 0;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < 0) RightPower = 0;
  }
  Motor(LeftPower, RightPower);
  PreError_Degree = Error;
}

void TracPIDBack(int Speed, float Kp, float Kd) {
  TuneMotor(Speed);
  int PID_Value = (Kp * Error) + (Kp * (Error - PreError_Degree_Back));
  int LeftPower = BackLeftBaseSpeed + PID_Value;
  int RightPower = BackRightBaseSpeed - PID_Value;
  if (ModePidStatus == 0) {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < 0) LeftPower = MinSpeed;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < 0) RightPower = MinSpeed;
  } else if (ModePidStatus == 1) {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < MinSpeed) LeftPower = MinSpeed;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < MinSpeed) RightPower = MinSpeed;
  } else if (ModePidStatus == 2) {
    if (LeftPower > LeftBaseSpeed) LeftPower = LeftBaseSpeed;
    if (LeftPower < -LeftBaseSpeed) LeftPower = -LeftBaseSpeed;
    if (RightPower > RightBaseSpeed) RightPower = RightBaseSpeed;
    if (RightPower < -RightBaseSpeed) RightPower = -RightBaseSpeed;
  } else {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < 0) LeftPower = 0;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < 0) RightPower = 0;
  }
  Motor(-LeftPower, -RightPower);
  PreError_Degree_Back = Error;
}

void TracPID(int Speed) {
  TuneMotor(Speed);
  int PID_Value = (Kp_Degree * Error) + (Kd_Degree * (Error - PreError_Degree));
  int LeftPower = LeftBaseSpeed + PID_Value;
  int RightPower = RightBaseSpeed - PID_Value;
  if (ModePidStatus == 0) {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < 0) LeftPower = MinSpeed;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < 0) RightPower = MinSpeed;
  } else if (ModePidStatus == 1) {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < MinSpeed) LeftPower = MinSpeed;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < MinSpeed) RightPower = MinSpeed;
  } else if (ModePidStatus == 2) {
    if (LeftPower > LeftBaseSpeed) LeftPower = LeftBaseSpeed;
    if (LeftPower < -LeftBaseSpeed) LeftPower = -LeftBaseSpeed;
    if (RightPower > RightBaseSpeed) RightPower = RightBaseSpeed;
    if (RightPower < -RightBaseSpeed) RightPower = -RightBaseSpeed;
  } else {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < 0) LeftPower = 0;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < 0) RightPower = 0;
  }
  Motor(LeftPower, RightPower);
  PreError_Degree = Error;
}

void TracPIDBack(int Speed) {
  TuneMotor(Speed);
  int PID_Value = (Kp_Degree * Error) + (Kd_Degree * (Error - PreError_Degree_Back));
  int LeftPower = LeftBaseSpeed + PID_Value;
  int RightPower = RightBaseSpeed - PID_Value;
  if (ModePidStatus == 0) {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < 0) LeftPower = MinSpeed;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < 0) RightPower = MinSpeed;
  } else if (ModePidStatus == 1) {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < MinSpeed) LeftPower = MinSpeed;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < MinSpeed) RightPower = MinSpeed;
  } else if (ModePidStatus == 2) {
    if (LeftPower > LeftBaseSpeed) LeftPower = LeftBaseSpeed;
    if (LeftPower < -LeftBaseSpeed) LeftPower = -LeftBaseSpeed;
    if (RightPower > RightBaseSpeed) RightPower = RightBaseSpeed;
    if (RightPower < -RightBaseSpeed) RightPower = -RightBaseSpeed;
  } else {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < 0) LeftPower = 0;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < 0) RightPower = 0;
  }
  Motor(-LeftPower, -RightPower);
  PreError_Degree_Back = Error;
}


int LastError_Cricle = 0;
void PID_Cricle(int Speed, float Kp, float Kd) {
  int Pos;
  ReadCalibrateF();
  if (F[3] > SR && F[4] > SR) {
    Pos = 3500;
  } else {
    Pos = readPositionF(300, 50);
  }
  int Error = Pos - 3500;
  int PID_Value = ((Kp / 1000) * Error) + ((Kd / 100) * (Error - LastError_Cricle));
  LastError_Cricle = Error;
  int LeftPower = LeftBaseSpeed + PID_Value;
  int RightPower = RightBaseSpeed - PID_Value;
  if (ModePidStatus == 0) {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < 0) LeftPower = MinSpeed;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < 0) RightPower = MinSpeed;
  } else if (ModePidStatus == 1) {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < MinSpeed) LeftPower = MinSpeed;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < MinSpeed) RightPower = MinSpeed;
  } else if (ModePidStatus == 2) {
    if (LeftPower > LeftBaseSpeed) LeftPower = LeftBaseSpeed;
    if (LeftPower < -LeftBaseSpeed) LeftPower = -LeftBaseSpeed;
    if (RightPower > RightBaseSpeed) RightPower = RightBaseSpeed;
    if (RightPower < -RightBaseSpeed) RightPower = -RightBaseSpeed;
  } else {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < 0) LeftPower = 0;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < 0) RightPower = 0;
  }
  Motor(LeftPower, RightPower);
}
void PID_Cricle(int Speed) {
  int Pos;
  ReadCalibrateF();
  if (F[3] > SR && F[4] > SR) {
    Pos = 3500;
  } else {
    Pos = readPositionF(300, 50);
  }
  int Error = Pos - 3500;
  int PID_Value = ((PID_Kp / 1000) * Error) + ((PID_Kd / 100) * (Error - LastError_Cricle));
  LastError_Cricle = Error;
  int LeftPower = LeftBaseSpeed + PID_Value;
  int RightPower = RightBaseSpeed - PID_Value;
  if (ModePidStatus == 0) {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < 0) LeftPower = MinSpeed;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < 0) RightPower = MinSpeed;
  } else if (ModePidStatus == 1) {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < MinSpeed) LeftPower = MinSpeed;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < MinSpeed) RightPower = MinSpeed;
  } else if (ModePidStatus == 2) {
    if (LeftPower > LeftBaseSpeed) LeftPower = LeftBaseSpeed;
    if (LeftPower < -LeftBaseSpeed) LeftPower = -LeftBaseSpeed;
    if (RightPower > RightBaseSpeed) RightPower = RightBaseSpeed;
    if (RightPower < -RightBaseSpeed) RightPower = -RightBaseSpeed;
  } else {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < 0) LeftPower = 0;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < 0) RightPower = 0;
  }
  Motor(LeftPower, RightPower);
}
//---------------------------------------- PID_CricleL 2800 ----------------------------------------------------------------------------------//
int LastError_CricleL = 0;
void PID_CricleL(int Speed, float Kp, float Kd) {
  TuneMotor(Speed);
  int Pos = readPositionF(300, 50);
  int Error = Pos - 4200;
  int PID_Value = ((Kp / 1000) * Error) + ((Kd / 100) * (Error - LastError_CricleL));
  LastError_CricleL = Error;
  int LeftPower = LeftBaseSpeed + PID_Value;
  int RightPower = RightBaseSpeed - PID_Value;
  if (ModePidStatus == 0) {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < 0) LeftPower = MinSpeed;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < 0) RightPower = MinSpeed;
  } else if (ModePidStatus == 1) {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < MinSpeed) LeftPower = MinSpeed;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < MinSpeed) RightPower = MinSpeed;
  } else if (ModePidStatus == 2) {
    if (LeftPower > LeftBaseSpeed) LeftPower = LeftBaseSpeed;
    if (LeftPower < -LeftBaseSpeed) LeftPower = -LeftBaseSpeed;
    if (RightPower > RightBaseSpeed) RightPower = RightBaseSpeed;
    if (RightPower < -RightBaseSpeed) RightPower = -RightBaseSpeed;
  } else {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < 0) LeftPower = 0;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < 0) RightPower = 0;
  }
  Motor(LeftPower, RightPower);
}
void PID_CricleL(int Speed) {
  TuneMotor(Speed);
  int Pos = readPositionF(300, 50);
  int Error = Pos - 4200;
  int PID_Value = ((PID_Kp / 1000) * Error) + ((PID_Kd / 100) * (Error - LastError_CricleL));
  LastError_CricleL = Error;
  int LeftPower = LeftBaseSpeed + PID_Value;
  int RightPower = RightBaseSpeed - PID_Value;
  if (ModePidStatus == 0) {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < 0) LeftPower = MinSpeed;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < 0) RightPower = MinSpeed;
  } else if (ModePidStatus == 1) {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < MinSpeed) LeftPower = MinSpeed;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < MinSpeed) RightPower = MinSpeed;
  } else if (ModePidStatus == 2) {
    if (LeftPower > LeftBaseSpeed) LeftPower = LeftBaseSpeed;
    if (LeftPower < -LeftBaseSpeed) LeftPower = -LeftBaseSpeed;
    if (RightPower > RightBaseSpeed) RightPower = RightBaseSpeed;
    if (RightPower < -RightBaseSpeed) RightPower = -RightBaseSpeed;
  } else {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < 0) LeftPower = 0;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < 0) RightPower = 0;
  }
  Motor(LeftPower, RightPower);
}

//---------------------------- PID_CricleR 4200 ----------------------------------------------------------------------------------//
int LastError_CricleR = 0;
void PID_CricleR(int Speed, float Kp, float Kd) {
  TuneMotor(Speed);
  int Pos = readPositionF(300, 50);
  int Error = Pos - 2800;
  int PID_Value = ((Kp / 1000) * Error) + ((Kd / 100) * (Error - LastError_CricleR));
  LastError_CricleR = Error;
  int LeftPower = LeftBaseSpeed + PID_Value;
  int RightPower = RightBaseSpeed - PID_Value;
  if (ModePidStatus == 0) {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < 0) LeftPower = MinSpeed;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < 0) RightPower = MinSpeed;
  } else if (ModePidStatus == 1) {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < MinSpeed) LeftPower = MinSpeed;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < MinSpeed) RightPower = MinSpeed;
  } else if (ModePidStatus == 2) {
    if (LeftPower > LeftBaseSpeed) LeftPower = LeftBaseSpeed;
    if (LeftPower < -LeftBaseSpeed) LeftPower = -LeftBaseSpeed;
    if (RightPower > RightBaseSpeed) RightPower = RightBaseSpeed;
    if (RightPower < -RightBaseSpeed) RightPower = -RightBaseSpeed;
  } else {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < 0) LeftPower = 0;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < 0) RightPower = 0;
  }
  Motor(LeftPower, RightPower);
}
void PID_CricleR(int Speed) {
  TuneMotor(Speed);
  int Pos = readPositionF(300, 50);
  int Error = Pos - 2800;
  int PID_Value = ((PID_Kp / 1000) * Error) + ((PID_Kd / 100) * (Error - LastError_CricleR));
  LastError_CricleR = Error;
  int LeftPower = LeftBaseSpeed + PID_Value;
  int RightPower = RightBaseSpeed - PID_Value;
  if (ModePidStatus == 0) {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < 0) LeftPower = MinSpeed;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < 0) RightPower = MinSpeed;
  } else if (ModePidStatus == 1) {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < MinSpeed) LeftPower = MinSpeed;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < MinSpeed) RightPower = MinSpeed;
  } else if (ModePidStatus == 2) {
    if (LeftPower > LeftBaseSpeed) LeftPower = LeftBaseSpeed;
    if (LeftPower < -LeftBaseSpeed) LeftPower = -LeftBaseSpeed;
    if (RightPower > RightBaseSpeed) RightPower = RightBaseSpeed;
    if (RightPower < -RightBaseSpeed) RightPower = -RightBaseSpeed;
  } else {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < 0) LeftPower = 0;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < 0) RightPower = 0;
  }
  Motor(LeftPower, RightPower);
}




int LastError_Cricle_Back = 0;
void PID_Cricle_Back(int Speed, float Kp, float Kd) {
  int Pos;
  ReadCalibrateB();
  if (B[3] > SR && B[4] > SR) {
    Pos = 3500;
  } else {
    Pos = readPositionB(300, 50);
  }
  int Error = Pos - 3500;
  int PID_Value = ((Kp / 1000) * Error) + ((Kd / 100) * (Error - LastError_Cricle_Back));
  LastError_Cricle_Back = Error;
  int LeftPower = LeftBaseSpeed + PID_Value;
  int RightPower = RightBaseSpeed - PID_Value;
  if (ModePidStatus == 0) {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < 0) LeftPower = MinSpeed;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < 0) RightPower = MinSpeed;
  } else if (ModePidStatus == 1) {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < MinSpeed) LeftPower = MinSpeed;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < MinSpeed) RightPower = MinSpeed;
  } else if (ModePidStatus == 2) {
    if (LeftPower > LeftBaseSpeed) LeftPower = LeftBaseSpeed;
    if (LeftPower < -LeftBaseSpeed) LeftPower = -LeftBaseSpeed;
    if (RightPower > RightBaseSpeed) RightPower = RightBaseSpeed;
    if (RightPower < -RightBaseSpeed) RightPower = -RightBaseSpeed;
  } else {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < 0) LeftPower = 0;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < 0) RightPower = 0;
  }
  Motor(-LeftPower, -RightPower);
}
void PID_Cricle_Back(int Speed) {
  int Pos;
  ReadCalibrateB();
  if (B[3] > SR && B[4] > SR) {
    Pos = 3500;
  } else {
    Pos = readPositionB(300, 50);
  }
  int Error = Pos - 3500;
  int PID_Value = ((PID_Kp / 1000) * Error) + ((PID_Kd / 100) * (Error - LastError_Cricle_Back));
  LastError_Cricle_Back = Error;
  int LeftPower = LeftBaseSpeed + PID_Value;
  int RightPower = RightBaseSpeed - PID_Value;
  if (ModePidStatus == 0) {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < 0) LeftPower = MinSpeed;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < 0) RightPower = MinSpeed;
  } else if (ModePidStatus == 1) {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < MinSpeed) LeftPower = MinSpeed;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < MinSpeed) RightPower = MinSpeed;
  } else if (ModePidStatus == 2) {
    if (LeftPower > LeftBaseSpeed) LeftPower = LeftBaseSpeed;
    if (LeftPower < -LeftBaseSpeed) LeftPower = -LeftBaseSpeed;
    if (RightPower > RightBaseSpeed) RightPower = RightBaseSpeed;
    if (RightPower < -RightBaseSpeed) RightPower = -RightBaseSpeed;
  } else {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < 0) LeftPower = 0;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < 0) RightPower = 0;
  }
  Motor(-LeftPower, -RightPower);
}
//---------------------------------------- PID_CricleL 2800 ----------------------------------------------------------------------------------//
int LastError_CricleL_Back = 0;
void PID_CricleL_Back(int Speed, float Kp, float Kd) {
  TuneMotor(Speed);
  int Pos = readPositionB(300, 50);
  int Error = Pos - 4200;
  int PID_Value = ((Kp / 1000) * Error) + ((Kd / 100) * (Error - LastError_CricleL_Back));
  LastError_CricleL_Back = Error;
  int LeftPower = LeftBaseSpeed + PID_Value;
  int RightPower = RightBaseSpeed - PID_Value;
  if (ModePidStatus == 0) {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < 0) LeftPower = MinSpeed;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < 0) RightPower = MinSpeed;
  } else if (ModePidStatus == 1) {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < MinSpeed) LeftPower = MinSpeed;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < MinSpeed) RightPower = MinSpeed;
  } else if (ModePidStatus == 2) {
    if (LeftPower > LeftBaseSpeed) LeftPower = LeftBaseSpeed;
    if (LeftPower < -LeftBaseSpeed) LeftPower = -LeftBaseSpeed;
    if (RightPower > RightBaseSpeed) RightPower = RightBaseSpeed;
    if (RightPower < -RightBaseSpeed) RightPower = -RightBaseSpeed;
  } else {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < 0) LeftPower = 0;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < 0) RightPower = 0;
  }
  Motor(LeftPower, RightPower);
}
void PID_CricleL_Back(int Speed) {
  TuneMotor(Speed);
  int Pos = readPositionB(300, 50);
  int Error = Pos - 4200;
  int PID_Value = ((PID_Kp / 1000) * Error) + ((PID_Kd / 100) * (Error - LastError_CricleL_Back));
  LastError_CricleL_Back = Error;
  int LeftPower = LeftBaseSpeed + PID_Value;
  int RightPower = RightBaseSpeed - PID_Value;
  if (ModePidStatus == 0) {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < 0) LeftPower = MinSpeed;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < 0) RightPower = MinSpeed;
  } else if (ModePidStatus == 1) {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < MinSpeed) LeftPower = MinSpeed;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < MinSpeed) RightPower = MinSpeed;
  } else if (ModePidStatus == 2) {
    if (LeftPower > LeftBaseSpeed) LeftPower = LeftBaseSpeed;
    if (LeftPower < -LeftBaseSpeed) LeftPower = -LeftBaseSpeed;
    if (RightPower > RightBaseSpeed) RightPower = RightBaseSpeed;
    if (RightPower < -RightBaseSpeed) RightPower = -RightBaseSpeed;
  } else {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < 0) LeftPower = 0;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < 0) RightPower = 0;
  }
  Motor(-LeftPower, -RightPower);
}

//---------------------------- PID_CricleR 4200 ----------------------------------------------------------------------------------//
int LastError_CricleR_Back = 0;
void PID_CricleR_Back(int Speed, float Kp, float Kd) {
  TuneMotor(Speed);
  int Pos = readPositionB(300, 50);
  int Error = Pos - 2800;
  int PID_Value = ((Kp / 1000) * Error) + ((Kd / 100) * (Error - LastError_CricleR_Back));
  LastError_CricleR_Back = Error;
  int LeftPower = LeftBaseSpeed + PID_Value;
  int RightPower = RightBaseSpeed - PID_Value;
  if (ModePidStatus == 0) {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < 0) LeftPower = MinSpeed;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < 0) RightPower = MinSpeed;
  } else if (ModePidStatus == 1) {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < MinSpeed) LeftPower = MinSpeed;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < MinSpeed) RightPower = MinSpeed;
  } else if (ModePidStatus == 2) {
    if (LeftPower > LeftBaseSpeed) LeftPower = LeftBaseSpeed;
    if (LeftPower < -LeftBaseSpeed) LeftPower = -LeftBaseSpeed;
    if (RightPower > RightBaseSpeed) RightPower = RightBaseSpeed;
    if (RightPower < -RightBaseSpeed) RightPower = -RightBaseSpeed;
  } else {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < 0) LeftPower = 0;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < 0) RightPower = 0;
  }
  Motor(-LeftPower, -RightPower);
}
void PID_CricleR_Back(int Speed) {
  TuneMotor(Speed);
  int Pos = readPositionB(300, 50);
  int Error = Pos - 4200;
  int PID_Value = ((PID_Kp / 1000) * Error) + ((PID_Kd / 100) * (Error - LastError_CricleR_Back));
  LastError_CricleR_Back = Error;
  int LeftPower = LeftBaseSpeed + PID_Value;
  int RightPower = RightBaseSpeed - PID_Value;
  if (ModePidStatus == 0) {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < 0) LeftPower = MinSpeed;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < 0) RightPower = MinSpeed;
  } else if (ModePidStatus == 1) {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < MinSpeed) LeftPower = MinSpeed;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < MinSpeed) RightPower = MinSpeed;
  } else if (ModePidStatus == 2) {
    if (LeftPower > LeftBaseSpeed) LeftPower = LeftBaseSpeed;
    if (LeftPower < -LeftBaseSpeed) LeftPower = -LeftBaseSpeed;
    if (RightPower > RightBaseSpeed) RightPower = RightBaseSpeed;
    if (RightPower < -RightBaseSpeed) RightPower = -RightBaseSpeed;
  } else {
    if (LeftPower > MaxSpeed) LeftPower = MaxSpeed;
    if (LeftPower < 0) LeftPower = 0;
    if (RightPower > MaxSpeed) RightPower = MaxSpeed;
    if (RightPower < 0) RightPower = 0;
  }
  Motor(-LeftPower, -RightPower);
}