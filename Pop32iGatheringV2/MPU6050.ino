#define BrakeSpeedIMU 100
#define BrakeTimeIMU 10
// float pvYaw;  // เปลี่ยนชนิดตัวแปรจาก float → int
// uint8_t rxCnt = 0, rxBuf[8];
// TurnLeftDegree(50,90,2); //เลี้ยวซ้ายใช้เข็มทิศ 0-359
      //0:เคลียร์มุมเริ่มต้น 1:ไม่เคลียร์มุมเริ่มต้น 2:เคลียร์มุมเริ่มต้นแต่มุมเลี้ยวที่ต้องการเหมือน 0
  //TurnRightDegree(100,90,2); //เลี้ยวขวาใช้เข็มทิศ 0-359
      //0:เคลียร์มุมเริ่มต้น 1:ไม่เคลียร์มุมเริ่มต้น 2:เคลียร์มุมเริ่มต้นแต่มุมเลี้ยวที่ต้องการ
void InitSerial1(){
  Serial1.begin(115200); 
  delay(100);
}
void zeroYaw()  //กำหนดมุมเริ่มต้นระนาบพื้นโลกเป็น 0
{
  Serial1.write(0XA5);
  Serial1.write(0X54);
  delay(60);
  Serial1.write(0XA5);
  Serial1.write(0X55);
  delay(60);
  Serial1.write(0XA5);
  Serial1.write(0X52);
  delay(60);
}

bool getIMU() {//0-360 องศา
  while (Serial1.available()) {
    rxBuf[rxCnt] = Serial1.read();
    if (rxCnt == 0 && rxBuf[0] != 0xAA) return false;
    rxCnt++;
    if (rxCnt == 8) {
      rxCnt = 0;
      if (rxBuf[0] == 0xAA && rxBuf[7] == 0x55) {
        pvYaw = (int16_t)(rxBuf[1] << 8 | rxBuf[2]) / 100.f;
        if(pvYaw<0) pvYaw = 360.000+pvYaw;  //เพิ่มเติม
        return true;
      }
    }
  }
  return false;
}

void ShowYaw() {//0-360 หมุนทวนเข็มนาฬิกา

  while (1) 
  {
    if (getIMU()) 
    {
      oled.clear();
      oled.text(0, 0, "Yaw=%f  ", pvYaw);
      oled.show();
    }
  }
}

void SpinLeftDegree(int TurnSpeed, float Degree, int Origin)  //เลี้ยวซ้ายใช้เข็มทิศ Degree 0-359
{                                                                //0:เคลียร์มุมเริ่มต้น 1:ไม่เคลียร์มุมเริ่มต้น 2:เคลียร์มุมเริ่มต้น
  int Status = 0;
  MotorStop(100);
  if (Origin != 1) zeroYaw();
  Motor(-TurnSpeed,TurnSpeed);
  for(int i=0; i<10; i++)
  {
    getIMU();
  }
  while (Status == 0) {
    if (getIMU()) {
      if ((pvYaw >= Degree-30) && (pvYaw <= Degree-0)) {
        Status = 1; 
      }
      else if(Degree==0) {
        if ((pvYaw >= 345) && (pvYaw <= 360)) {
        Status = 1;
        }
      }
    }
  }
  Status = 0;
  Motor(-50,50);
  while (Status == 0) {
    if (getIMU()) {
      if ((pvYaw >= Degree-5) && (pvYaw <= Degree+5)) {
        Status = 1; 
      }
      else if(Degree==0) {
        if ((pvYaw >= 355) || (pvYaw <= 5)) {
        Status = 1;
        }
      }
    }
  }
  Motor(BrakeSpeedIMU,-BrakeSpeedIMU);
  delay(BrakeTimeIMU);
  MotorStop();
}
void SpinRightDegree(int TurnSpeed, float Degree, int Origin)  //เลี้ยวขวาใช้เข็มทิศ 0-359
{                                                              //0:เคลียร์มุมเริ่มต้น 1:ไม่เคลียร์มุมเริ่มต้น 2:เคลียร์มุมเริ่มต้นแต่มุมเลี้ยวที่ต้องการ
  int Status = 0;
  MotorStop();
  if (Origin != 1) zeroYaw();
  Motor(TurnSpeed,-TurnSpeed);
  for(int i=0; i<10; i++)
  {
    getIMU();
  }
  while (Status == 0) {
    if (getIMU()) {
      if (Origin == 2) {
        if(Degree==0) break;
        if ((360-pvYaw >= Degree-30) && (360-pvYaw <= Degree-0)) {
        Status = 1; 
        }
      } else if ((pvYaw <= Degree+30) && (pvYaw >= Degree)) {
          Status = 1;
        } else if(Degree>=330) {
          if ((pvYaw <= Degree-330) || (pvYaw >= 330)) Status = 1;
        }
    }
  }
  Status = 0;
  Motor(50,-50);
  while (Status == 0) {
    if (getIMU()) {
      if (Origin == 2) {
        if(Degree==0) break;
        if ((360-pvYaw >= Degree-5) && (360-pvYaw <= Degree+5)) {
          Status = 1;
        } else if(Degree>=355) {
          if ((360-pvYaw >= 355) || (360-pvYaw <= 5)) {
          Status = 1; 
          }
        }
      } else if ((pvYaw <= Degree+5) && (pvYaw >= Degree-5)) {
          Status = 1;
        } else if(Degree>=355) {
          if ((pvYaw <= Degree-355) || (pvYaw >= Degree-5)) Status = 1;
        }
    }
  }
  Motor(-BrakeSpeedIMU,BrakeSpeedIMU);
  delay(BrakeTimeIMU);
  MotorStop();
}


void CurveLeftDegree(int TurnSpeed, float Degree, int Origin)   //โค้งซ้ายใช้เข็มทิศ Degree 0-359
{                                                                //0:เคลียร์มุมเริ่มต้น 1:ไม่เคลียร์มุมเริ่มต้น 2:เคลียร์มุมเริ่มต้น
  int Status = 0;
  if (Origin != 1) zeroYaw();
  Motor(0,TurnSpeed);
  for(int i=0; i<10; i++)
  {
    getIMU();
  }
  while (Status == 0) {
    if (getIMU()) {
      if ((pvYaw >= Degree-25) && (pvYaw <= Degree-0)) {
        Status = 1; 
      }
      else if(Degree==0) {
        if ((pvYaw >= 345) && (pvYaw <= 360)) {
        Status = 1;
        }
      }
    }
  }
  Status = 0;
  Motor(0,50);
  while (Status == 0) {
    if (getIMU()) {
      if ((pvYaw >= Degree-5) && (pvYaw <= Degree+5)) {
        Status = 1; 
      }
      else if(Degree==0) {
        if ((pvYaw >= 355) || (pvYaw <= 5)) {
        Status = 1;
        }
      }
    }
  }
}
void CurveRightDegree(int TurnSpeed, float Degree, int Origin)  //โค้งขวาใช้เข็มทิศ 0-359
{                                                              //0:เคลียร์มุมเริ่มต้น 1:ไม่เคลียร์มุมเริ่มต้น 2:เคลียร์มุมเริ่มต้นแต่มุมเลี้ยวที่ต้องการ
  int Status = 0;
  if (Origin != 1) zeroYaw();
  Motor(TurnSpeed,0);
  for(int i=0; i<10; i++)
  {
    getIMU();
  }
  while (Status == 0) {
    if (getIMU()) {
      if (Origin == 2) {
        if(Degree==0) break;
        if ((360-pvYaw >= Degree-25) && (360-pvYaw <= Degree-0)) {
        Status = 1; 
        }
      } else if ((pvYaw <= Degree+25) && (pvYaw >= Degree)) {
          Status = 1;
        } else if(Degree>=330) {
          if ((pvYaw <= Degree-335) || (pvYaw >= 335)) Status = 1;
        }
    }
  }
  Status = 0;
  Motor(50,0);
  while (Status == 0) {
    if (getIMU()) {
      if (Origin == 2) {
        if(Degree==0) break;
        if ((360-pvYaw >= Degree-5) && (360-pvYaw <= Degree+5)) {
          Status = 1;
        } else if(Degree>=355) {
          if ((360-pvYaw >= 355) || (360-pvYaw <= 5)) {
          Status = 1; 
          }
        }
      } else if ((pvYaw <= Degree+5) && (pvYaw >= Degree-5)) {
          Status = 1;
        } else if(Degree>=355) {
          if ((pvYaw <= Degree-355) || (pvYaw >= Degree-5)) Status = 1;
        }
    }
  }
}
void CurveLeftDegreeBack(int TurnSpeed, float Degree, int Origin)//ถอยโค้งซ้ายใช้เข็มทิศ Degree 0-359
{                                                                //0:เคลียร์มุมเริ่มต้น 1:ไม่เคลียร์มุมเริ่มต้น 2:เคลียร์มุมเริ่มต้น
  int Status = 0;
  if (Origin != 1) zeroYaw();
  Motor(-TurnSpeed,0);
  for(int i=0; i<10; i++)
  {
    getIMU();
  }
  while (Status == 0) {
    if (getIMU()) {
      if ((pvYaw >= Degree-25) && (pvYaw <= Degree-0)) {
        Status = 1; 
      }
      else if(Degree==0) {
        if ((pvYaw >= 345) && (pvYaw <= 360)) {
        Status = 1;
        }
      }
    }
  }
  Status = 0;
  Motor(-50,0);
  while (Status == 0) {
    if (getIMU()) {
      if ((pvYaw >= Degree-5) && (pvYaw <= Degree+5)) {
        Status = 1; 
      }
      else if(Degree==0) {
        if ((pvYaw >= 355) || (pvYaw <= 5)) {
        Status = 1;
        }
      }
    }
  }
}
void CurveRightDegreeBack(int TurnSpeed, float Degree, int Origin)  //ถอยโค้งขวาใช้เข็มทิศ 0-359
{                                                              //0:เคลียร์มุมเริ่มต้น 1:ไม่เคลียร์มุมเริ่มต้น 2:เคลียร์มุมเริ่มต้นแต่มุมเลี้ยวที่ต้องการ
  int Status = 0;
  if (Origin != 1) zeroYaw();
  Motor(0,-TurnSpeed);
  for(int i=0; i<10; i++)
  {
    getIMU();
  }
  while (Status == 0) {
    if (getIMU()) {
      if (Origin == 2) {
        if(Degree==0) break;
        if ((360-pvYaw >= Degree-25) && (360-pvYaw <= Degree-0)) {
        Status = 1; 
        }
      } else if ((pvYaw <= Degree+25) && (pvYaw >= Degree)) {
          Status = 1;
        } else if(Degree>=330) {
          if ((pvYaw <= Degree-335) || (pvYaw >= 335)) Status = 1;
        }
    }
  }
  Status = 0;
 Motor(0,-50);
  while (Status == 0) {
    if (getIMU()) {
      if (Origin == 2) {
        if(Degree==0) break;
        if ((360-pvYaw >= Degree-5) && (360-pvYaw <= Degree+5)) {
          Status = 1;
        } else if(Degree>=355) {
          if ((360-pvYaw >= 355) || (360-pvYaw <= 5)) {
          Status = 1; 
          }
        }
      } else if ((pvYaw <= Degree+5) && (pvYaw >= Degree-5)) {
          Status = 1;
        } else if(Degree>=355) {
          if ((pvYaw <= Degree-355) || (pvYaw >= Degree-5)) Status = 1;
        }
    }
  }
}
