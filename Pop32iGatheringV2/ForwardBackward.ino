void Motor(int SpdL, int SpdR) {
  MOTOR(1, SpdL);
  MOTOR(2, SpdR);
}

void MotorSensorF(int Speed, int numSensor) {
  TuneMotor(abs(Speed));
  
  while (1) {
    ReadCalibrateF();
    if (F[numSensor] >= 501) {
      if (Speed >= 0) {
        // เดินหน้า
        while (F[0] > 550 && F[7] > 550) {
          Motor(LeftBaseSpeed, RightBaseSpeed);
          ReadCalibrateF();
        }
        delay(10);
      } else {
        // ถอยหลังเล็กน้อย
        while (F[0] > 550 && F[7] > 550) {
          Motor(-BackLeftBaseSpeed, -BackRightBaseSpeed);
          ReadCalibrateF();
        }
        delay(10);
      }

      // หยุดมอเตอร์หลังเข้าเงื่อนไข และออกจากลูปหลัก
      MotorStop(0);
      Beep(50);
      break;
    } else if (Speed < 0) {
      Motor(-BackLeftBaseSpeed, -BackRightBaseSpeed);
    } else {
      Motor(LeftBaseSpeed, RightBaseSpeed);
    }
  }
}



void MotorSensorF_Degree(int Speed, float Kp, float Kd, int numSensor, int Degree) {
  TuneMotor(abs(Speed));
  Error = 0;
  PreError = 0;
  zeroYaw();
  for (int i = 0; i < 10; i++) {
    getIMU();
  }
  while (1) {
    ReadCalibrateF();
    if (F[numSensor] >= 501) {
      if (Speed >= 0) {
        // เดินหน้า
        while (F[0] > 550 && F[7] > 550) {
          Motor(LeftBaseSpeed, RightBaseSpeed);
          ReadCalibrateF();
        }
        delay(10);
      } else {
        // ถอยหลังเล็กน้อย
        while (F[0] > 550 && F[7] > 550) {
          Motor(-BackLeftBaseSpeed, -BackRightBaseSpeed);
          ReadCalibrateF();
        }
        delay(10);
      }
      MotorStop(0);
      Beep(50);
      break;
    } else if (Speed < 0) {
      CalErrorGyroBack(Degree);
      TracPIDBack(abs(Speed), Kp, Kd);
      StartTimer3();
      while ((ReadTimer3() < 10)) {
        CalErrorGyroBack(Degree);
      }
    } else {
      CalErrorGyro(Degree);
      TracPID(Speed, Kp, Kd);
      StartTimer3();
      while ((ReadTimer3() < 10)) {
        CalErrorGyro(Degree);
      }
    }
  }
}

void MotorSensorB(int Speed, int numSensor) {
  TuneMotor(abs(Speed));
  while (1) {
    ReadCalibrateB();
    if (B[numSensor] >= 501) {
      if (Speed >= 0) {
        // เดินหน้า
        while (B[0] > 550 && B[7] > 550) {
          Motor(LeftBaseSpeed, RightBaseSpeed);
          ReadCalibrateB();
        }
        delay(10);
      } else {
        // ถอยหลังเล็กน้อย
        while (B[0] > 550 && B[7] > 550) {
          Motor(-BackLeftBaseSpeed, -BackRightBaseSpeed);
          ReadCalibrateB();
        }
        delay(10);
      }
      MotorStop(0);
      Beep(50);
      break;
    } else if (Speed < 0) {
      Motor(-BackLeftBaseSpeed, -BackRightBaseSpeed);
    } else {
      Motor(LeftBaseSpeed, RightBaseSpeed);
    }
  }
}

void MotorSensorB_Degree(int Speed, float Kp, float Kd, int numSensor, int Degree) {
  TuneMotor(abs(Speed));
  Error = 0;
  PreError = 0;
  zeroYaw();
  for (int i = 0; i < 10; i++) {
    getIMU();
  }
  while (1) {
    ReadCalibrateB();
    if (B[numSensor] >= 501) {
      if (Speed >= 0) {
        // เดินหน้า
        while (B[0] > 550 && B[7] > 550) {
          Motor(LeftBaseSpeed, RightBaseSpeed);
          ReadCalibrateB();
        }
        delay(10);
      } else {
        // ถอยหลังเล็กน้อย
        while (B[0] > 550 && B[7] > 550) {
          Motor(-BackLeftBaseSpeed, -BackRightBaseSpeed);
          ReadCalibrateB();
        }
        delay(10);
      }
      MotorStop(0);
      Beep(50);
      break;
    } else if (Speed < 0) {
      CalErrorGyroBack(Degree);
      TracPIDBack(abs(Speed), Kp, Kd);
      StartTimer3();
      while ((ReadTimer3() < 10)) {
        CalErrorGyroBack(Degree);
      }
    } else {
      CalErrorGyro(Degree);
      TracPID(Speed, Kp, Kd);
      StartTimer3();
      while ((ReadTimer3() < 10)) {
        CalErrorGyro(Degree);
      }
    }
  }
}

void MotorSensorC(int Speed, char numSensor) {
  TuneMotor(abs(Speed));
  // Map numSensor → sensorIndex
  int sensorIndex = -1;
  switch (numSensor) {
    case 0: sensorIndex = 0; break;
    case 1: sensorIndex = 1; break;
    case 2: sensorIndex = 2; break;
    case 3: sensorIndex = 3; break;
    default:
      // numSensor ผิด → ออก
      return;
  }

  while (1) {
    ReadCalibrateC();
    // ตรวจจับเส้น
    if (C[sensorIndex] >= 501) {
      if (Speed >= 0) {
        // เดินหน้า
        while (C[sensorIndex] >= 501 ) {
          Motor(LeftBaseSpeed, RightBaseSpeed);
          ReadCalibrateC();
        }
        delay(10);
      } else {
        // ถอยหลังเล็กน้อย
        while (C[sensorIndex] >= 501) {
          Motor(-BackLeftBaseSpeed, -BackRightBaseSpeed);
          ReadCalibrateC();
        }
        delay(10);
      }
      MotorStop(0);
      Beep(50);
      break;
    }

    // ขับเดินหน้า/ถอยหลัง
    if (Speed < 0) {
      Motor(-BackLeftBaseSpeed, -BackRightBaseSpeed);
    } else {
      Motor(LeftBaseSpeed, RightBaseSpeed);
    }
  }
}


void MotorSensorC_Degree(int Speed, float Kp, float Kd, char numSensor, int Degree) {
  TuneMotor(abs(Speed));
  Error = 0;
  PreError = 0;
  zeroYaw();
  for (int i = 0; i < 10; i++) {
    getIMU();
  }

  // Map numSensor → sensorIndex ใน array C[]
  int sensorIndex = -1;

  switch (numSensor) {
    case 0: sensorIndex = 0; break;
    case 1: sensorIndex = 1; break;
    case 2: sensorIndex = 2; break;
    case 3: sensorIndex = 3; break;
    default:
      // กรณีรับ numSensor ที่ไม่ถูกต้อง → ออกจากฟังก์ชัน
      return;
  }

  while (1) {
    ReadCalibrateC();
    // ถ้า sensor ตรวจจับถึงเส้น → หยุดมอเตอร์และออกจากลูป
    if (C[sensorIndex] >= 501) {
      if (Speed >= 0) {
        // เดินหน้า
        while (C[sensorIndex] >= 501 ) {
          Motor(LeftBaseSpeed, RightBaseSpeed);
          ReadCalibrateC();
        }
        delay(10);
      } else {
        // ถอยหลังเล็กน้อย
        while (C[sensorIndex] >= 501) {
          Motor(-BackLeftBaseSpeed, -BackRightBaseSpeed);
          ReadCalibrateC();
        }
        delay(10);
      }
      MotorStop(0);
      Beep(50);
      break;
    }
    // เลือกใช้ CalErrorGyro หรือ CalErrorGyroBack ตามทิศทาง Speed
    if (Speed < 0) {
      CalErrorGyroBack(Degree);
      TracPIDBack(abs(Speed), Kp, Kd);
      StartTimer3();
      while (ReadTimer3() < 10) {
        CalErrorGyroBack(Degree);
      }
    } else {
      CalErrorGyro(Degree);
      TracPID(Speed, Kp, Kd);
      StartTimer3();
      while (ReadTimer3() < 10) {
        CalErrorGyro(Degree);
      }
    }
  }
}


void MotorSensorF_Degree(int Speed, int numSensor, int Degree) {
  TuneMotor(abs(Speed));
  Error = 0;
  PreError = 0;
  zeroYaw();
  for (int i = 0; i < 10; i++) {
    getIMU();
  }
  while (1) {
    ReadCalibrateF();
    if (F[numSensor] >= 501) {
      if (Speed >= 0) {
        // เดินหน้า
        while (F[0] > 550 && F[7] > 550) {
          Motor(LeftBaseSpeed, RightBaseSpeed);
          ReadCalibrateF();
        }
        delay(10);
      } else {
        // ถอยหลังเล็กน้อย
        while (F[0] > 550 && F[7] > 550) {
          Motor(-BackLeftBaseSpeed, -BackRightBaseSpeed);
          ReadCalibrateF();
        }
        delay(10);
      }
      MotorStop(0);
      Beep(50);
      break;
    } else if (Speed < 0) {
      CalErrorGyroBack(Degree);
      TracPIDBack(abs(Speed));
      StartTimer3();
      while ((ReadTimer3() < 10)) {
        CalErrorGyroBack(Degree);
      }
    } else {
      CalErrorGyro(Degree);
      TracPID(Speed);
      StartTimer3();
      while ((ReadTimer3() < 10)) {
        CalErrorGyro(Degree);
      }
    }
  }
}
void MotorSensorC_Degree(int Speed, char numSensor, int Degree) {
  TuneMotor(abs(Speed));
  Error = 0;
  PreError = 0;
  zeroYaw();
  for (int i = 0; i < 10; i++) {
    getIMU();
  }

  // Map numSensor → sensorIndex ใน array C[]
  int sensorIndex = -1;

  switch (numSensor) {
    case 0: sensorIndex = 0; break;
    case 1: sensorIndex = 1; break;
    case 2: sensorIndex = 2; break;
    case 3: sensorIndex = 3; break;
    default:
      // กรณีรับ numSensor ที่ไม่ถูกต้อง → ออกจากฟังก์ชัน
      return;
  }

  while (1) {
    ReadCalibrateC();
    // ถ้า sensor ตรวจจับถึงเส้น → หยุดมอเตอร์และออกจากลูป
    if (C[sensorIndex] >= 501) {
      if (Speed >= 0) {
        // เดินหน้า
        while (C[sensorIndex] >= 501 ) {
          Motor(LeftBaseSpeed, RightBaseSpeed);
          ReadCalibrateC();
        }
        delay(10);
      } else {
        // ถอยหลังเล็กน้อย
        while (C[sensorIndex] >= 501) {
          Motor(-BackLeftBaseSpeed, -BackRightBaseSpeed);
          ReadCalibrateC();
        }
        delay(10);
      }
      MotorStop(0);
      Beep(50);
      break;
    }
    // เลือกใช้ CalErrorGyro หรือ CalErrorGyroBack ตามทิศทาง Speed
    if (Speed < 0) {
      CalErrorGyroBack(Degree);
      TracPIDBack(abs(Speed));
      StartTimer3();
      while (ReadTimer3() < 10) {
        CalErrorGyroBack(Degree);
      }
    } else {
      CalErrorGyro(Degree);
      TracPID(Speed);
      StartTimer3();
      while (ReadTimer3() < 10) {
        CalErrorGyro(Degree);
      }
    }
  }
}

void MotorSensorB_Degree(int Speed, int numSensor, int Degree) {
  
  TuneMotor(abs(Speed));
  Error = 0;
  PreError = 0;
  zeroYaw();
  for (int i = 0; i < 10; i++) {
    getIMU();
  }
  while (1) {
    ReadCalibrateB();
    if (B[numSensor] >= 501) {
       if (Speed >= 0) {
        // เดินหน้า
        while (B[0] > 550 && B[7] > 550) {
          Motor(LeftBaseSpeed, RightBaseSpeed);
          ReadCalibrateB();
        }
      } else {
        // ถอยหลังเล็กน้อย
        while (B[0] > 550 && B[7] > 550) {
          Motor(-BackLeftBaseSpeed, -BackRightBaseSpeed);
          ReadCalibrateB();
        }
        
      }
      delay(10);
      MotorStop(0);
      Beep(50);
      break;
    } else if (Speed < 0) {
      CalErrorGyroBack(Degree);
      TracPIDBack(abs(Speed));
      StartTimer3();
      while ((ReadTimer3() < 10)) {
        CalErrorGyroBack(Degree);
      }
    } else {
      CalErrorGyro(Degree);
      TracPID(Speed);
      StartTimer3();
      while ((ReadTimer3() < 10)) {
        CalErrorGyro(Degree);
      }
    }
  }
}
void SetCenterSpeed(int tctv) {
  tct = tctv;
  bct = tctv;
}

void ToCenter() {
  TuneMotor(tct);
  Motor(LeftBaseSpeed, RightBaseSpeed);
  BZON();
  while (1) {
    ReadCalibrateC();
    Motor(LeftBaseSpeed, RightBaseSpeed);
    if (C[0] >= 501 || C[1] >= 501) {
      Motor(-LeftBaseSpeed, -RightBaseSpeed);
      delay(5);
      MotorStop();
      delay(5);
      BZOFF();
      break;
    }
  }
}

void ToCenter_W() {
  TuneMotor(tct);
  Motor(LeftBaseSpeed, RightBaseSpeed);
  BZON();
  while (1) {
    ReadCalibrateC();
    Motor(LeftBaseSpeed, RightBaseSpeed);
    if (C[0] >= 501 || C[1] >= 501) {
      Motor(-LeftBaseSpeed, -RightBaseSpeed);
      delay(5);
      MotorStop();
      delay(5);
      BZOFF();
      break;
    }
  }
}

void ToCenterFL() {
  TuneMotor(tct);
  Motor(LeftBaseSpeed, RightBaseSpeed);
  BZON();
  while (1) {
    ReadCalibrateC();
    Motor(LeftBaseSpeed, RightBaseSpeed);
    if (C[0] >= 501) {
      Motor(-LeftBaseSpeed, -RightBaseSpeed);
      delay(5);
      MotorStop();
      delay(5);
      BZOFF();
      break;
    }
  }
}

void ToCenterFR() {
  TuneMotor(tct);
  Motor(LeftBaseSpeed, RightBaseSpeed);
  BZON();
  while (1) {
    ReadCalibrateC();
    Motor(LeftBaseSpeed, RightBaseSpeed);
    if (C[1] >= 501) {
      Motor(-LeftBaseSpeed, -RightBaseSpeed);
      delay(5);
      MotorStop();
      delay(5);
      BZOFF();
      break;
    }
  }
}

void ToCenterFront() {
  TuneMotor(bct);
  Motor(-BackLeftBaseSpeed, -BackRightBaseSpeed);
  BZON();
  while (1) {
    ReadCalibrateC();
    Motor(-BackLeftBaseSpeed, -BackRightBaseSpeed);
    if (C[0] >= 501 || C[1] >= 501) {
      Motor(BackLeftBaseSpeed, BackRightBaseSpeed);
      delay(5);
      MotorStop();
      delay(5);
      BZOFF();
      break;
    }
  }
}

void ToCenterBack() {
  TuneMotor(tct);
  Motor(LeftBaseSpeed, RightBaseSpeed);
  delay(50);
  while (1) {
    ReadCalibrateC();
    Motor(LeftBaseSpeed, RightBaseSpeed);
    if (C[2] >= 501 || C[3] >= 501) {
      Motor(-LeftBaseSpeed, -RightBaseSpeed);
      delay(5);
      MotorStop();
      delay(5);
      BZOFF();
      break;
    }
  }
}

void BackCenter() {
  TuneMotor(bct);
  Motor(-BackLeftBaseSpeed, -BackRightBaseSpeed);
  BZON();
  while (1) {
    ReadCalibrateC();
    Motor(-BackLeftBaseSpeed, -BackRightBaseSpeed);
    if (C[2] >= 501 || C[3] >= 501) {
      Motor(BackLeftBaseSpeed, BackRightBaseSpeed);
      delay(5);
      MotorStop();
      delay(5);
      BZOFF();
      break;
    }
  }
}

void BackCenterFront() {
  TuneMotor(bct);
  Motor(-BackLeftBaseSpeed, -BackRightBaseSpeed);
  BZON();
  while (1) {
    ReadCalibrateC();
    Motor(-BackLeftBaseSpeed, -BackRightBaseSpeed);
    if (C[0] >= 501 || C[1] >= 501) {
      Motor(BackLeftBaseSpeed, BackRightBaseSpeed);
      delay(5);
      MotorStop();
      delay(5);
      BZOFF();
      break;
    }
  }
}

void MotorStop() {
  Motor(0, 0);
}

void MotorStop(int Time) {
  Motor(0, 0);
  delay(Time);
}

void MotorBreake(int time) {
  __MACRO_M1DIR_OUT0;
  __MACRO_M1DIR_OUT1;
  analogWrite(M1EN, 255);

  __MACRO_M2DIR_OUT0;
  __MACRO_M2DIR_OUT1;
  analogWrite(M2EN, 255);

  __MACRO_M3DIR_OUT0;
  __MACRO_M3DIR_OUT1;
  analogWrite(M3EN, 255);

  __MACRO_M4DIR_OUT0;
  __MACRO_M4DIR_OUT1;
  analogWrite(M4EN, 255);

  __motorLastpow = 0;
  delay(time);
}

void ForwardSpeedTime(int Speed, int Time) {
  TuneMotor(Speed);
  Motor(LeftBaseSpeed, RightBaseSpeed);
  delay(Time);
}
void BackwardSpeedTime(int Speed, int Time) {
  TuneMotor(Speed);
  Motor(-BackLeftBaseSpeed, -BackRightBaseSpeed);
  delay(Time);
}

void MOTOR(char ch, int pow) {
  long p = 0;
  if (pow >= -255 && pow <= 255) {
    __motorLastpow = pow;
    p = (long)pow;
    if (ch == 1 && pow >= 0) {
      __MACRO_M1DIR_OUT0
      analogWrite(M1EN, (int)p);
    } else if (ch == 1 && pow < 0) {
      __MACRO_M1DIR_OUT1
      analogWrite(M1EN, -(int)p);
    } else if (ch == 2 && pow >= 0) {
      __MACRO_M2DIR_OUT0
      analogWrite(M2EN, (int)p);
    } else if (ch == 2 && pow < 0) {
      __MACRO_M2DIR_OUT1
      analogWrite(M2EN, -(int)p);
    }

    else if (ch == 3 && pow >= 0) {
      __MACRO_M3DIR_OUT0
      analogWrite(M3EN, (int)p);
    } else if (ch == 3 && pow < 0) {
      __MACRO_M3DIR_OUT1
      analogWrite(M3EN, -(int)p);
    } else if (ch == 4 && pow >= 0) {
      __MACRO_M4DIR_OUT0
      analogWrite(M4EN, (int)p);
    } else if (ch == 4 && pow < 0) {
      __MACRO_M4DIR_OUT1
      analogWrite(M4EN, -(int)p);
    }
  }
}

void motor_short_brake_all(int ms) {
  digitalWrite(M1DIR, LOW);
  analogWrite(M1EN, 255);

  digitalWrite(M2DIR, LOW);
  analogWrite(M2EN, 255);

  digitalWrite(M3DIR, LOW);
  analogWrite(M3EN, 255);

  digitalWrite(M4DIR, LOW);
  analogWrite(M4EN, 255);

  delay(ms);
}
