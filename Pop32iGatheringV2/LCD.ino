void ShowCalibate() {
  oled.clear();
  oled.text(3, 0, "start caribrate Front Sensor");
  oled.show();
}
void ShowAutoCalibate() {
  oled.clear();
  oled.text(3, 0, "    AutoCalibrattion");
  oled.show();
}

void FinishCalibate() {
  oled.clear();
  oled.text(2, 0, "          Finish   ");
  oled.text(3, 0, " caribrate Front Sensor");
  oled.text(3, 0, "Press OK To Start");
  oled.show();
}

void StartRound() {
  oled.clear();
  oled.text(2, 0, "          Start   ");
  oled.text(3, 0, " Follower Line");
  oled.show();
}
void ShowStart() {
  oled.clear();                           //เคลียร์หน้าจอ
  oled.mode(0);                           //หมุนหน้าจอ 0 องศา
  oled.textSize(1);                       //กำหนดขนาดตัวอักษร
  oled.text(0, 0, "    CRN 2 Robotics");  //กำหนดข้อความที่จะแสดง
  oled.text(1, 0, "     Chearavanont 2");
  oled.text(2, 0, " SW_OK : Normal");
  oled.text(3, 0, " SW_OK > 2s Caribrate");
  oled.text(4, 0, " SW_A : Caribrate ");
  oled.text(5, 0, " SW_A > 2s : SetServo");
  oled.text(6, 0, " SW_B : Sumvalue");
  oled.text(7, 0, " SW_B > 2s : ShowAnalog");
  oled.show();
}

void Show9Analog() {
  beep(0);
  int mode = 0;     // เริ่มที่ Front = 0
  int lastSWB = 0;  // ป้องกันกดค้าง

  while (1) {
    // เช็คปุ่ม SW_B() ถ้ามีการกดใหม่
    if (SW_B() && !lastSWB) {
      mode++;
      if (mode >= 3) mode = 0;  // วนกลับเป็น 0
    }
    lastSWB = SW_B();  // บันทึกสถานะปุ่มล่าสุด

    oled.clear();

    if (mode == 0) {
      // อ่าน Front
      ReadSensorF();
      oled.text(0, 0, "Mode: Front");
      oled.text(1, 0, "F0 : %d", F[0]);
      oled.text(2, 0, "F1 : %d", F[1]);
      oled.text(3, 0, "F2 : %d", F[2]);
      oled.text(4, 0, "F3 : %d", F[3]);
      oled.text(5, 0, "F4 : %d", F[4]);
      oled.text(6, 0, "F5 : %d", F[5]);
      oled.text(7, 0, "F6 : %d", F[6]);
      oled.text(1, 10, "F7 : %d", F[7]);
    } else if (mode == 1) {
      // อ่าน Center
      ReadSensorC();
      oled.text(0, 0, "Mode: Center");
      oled.text(1, 0, "C0 : %d", C[0]);
      oled.text(2, 0, "C1 : %d", C[1]);
  
    } else if (mode == 2) {
      // อ่าน Back
      ReadSensorB();
      oled.text(0, 0, "Mode: Back");
      oled.text(1, 0, "B0 : %d", B[0]);
      oled.text(2, 0, "B1 : %d", B[1]);
      oled.text(3, 0, "B2 : %d", B[2]);
      oled.text(4, 0, "B3 : %d", B[3]);
      oled.text(5, 0, "B4 : %d", B[4]);
      oled.text(6, 0, "B5 : %d", B[5]);
      oled.text(7, 0, "B6 : %d", B[6]);
      oled.text(1, 10, "B7 : %d", B[7]);
    }

    oled.show();

    delay(100);  // หน่วงเวลาให้แสดงผลทัน
  }
}


void ShowReadCalibrate() {
  beep(0);
  int mode = 0;     // เริ่มที่ Front = 0
  int lastSWA = 0;  // ป้องกันกดค้าง

  while (1) {
    // เช็คปุ่ม SW_B() ถ้ามีการกดใหม่
    if (SW_A() && !lastSWA) {
      mode++;
      if (mode >= 3) mode = 0;  // วนกลับเป็น 0
    }
    lastSWA = SW_A();  // บันทึกสถานะปุ่มล่าสุด

    oled.clear();

    if (mode == 0) {
      // อ่าน Front
      ReadCalibrateF();
      oled.text(0, 0, "Mode: Front");
      oled.text(1, 0, "F0 : %d", F[0]);
      oled.text(2, 0, "F1 : %d", F[1]);
      oled.text(3, 0, "F2 : %d", F[2]);
      oled.text(4, 0, "F3 : %d", F[3]);
      oled.text(5, 0, "F4 : %d", F[4]);
      oled.text(6, 0, "F5 : %d", F[5]);
      oled.text(7, 0, "F6 : %d", F[6]);
      oled.text(1, 10, "F7 : %d", F[7]);
    } else if (mode == 1) {
      // อ่าน Center
      ReadCalibrateC();
      oled.text(0, 0, "Mode: Center");
      oled.text(1, 0, "C0 : %d", C[0]);
      oled.text(2, 0, "C1 : %d", C[1]);
      oled.text(3, 0, "C2 : %d", C[2]);
      oled.text(4, 0, "C3 : %d", C[3]);
    } else if (mode == 2) {
      // อ่าน Back
      ReadCalibrateB();
      oled.text(0, 0, "Mode: Back");
      oled.text(1, 0, "B0 : %d", B[0]);
      oled.text(2, 0, "B1 : %d", B[1]);
      oled.text(3, 0, "B2 : %d", B[2]);
      oled.text(4, 0, "B3 : %d", B[3]);
      oled.text(5, 0, "B4 : %d", B[4]);
      oled.text(6, 0, "B5 : %d", B[5]);
      oled.text(7, 0, "B6 : %d", B[6]);
      oled.text(1, 10, "B7 : %d", B[7]);
    }

    oled.show();

    delay(100);  // หน่วงเวลาให้แสดงผลทัน
  }
}

void ShowCaliberateRobotSensor() {
  beep(0);
  beep(0);
  delay(300);
  oled.clear();
  oled.text(0, 0, "Press OK caribrate");
  oled.text(1, 0, " Front Sensor");
  oled.show();
  SW_OK_press();  // รอจนกว่าจะกดปุ่ม OK
  beep(0);
  CalibrateSensor(20, 200);
  beep(0);
  oled.clear();
  oled.text(0, 0, "Finish Front Sensor");
  oled.text(1, 0, "Press OK caribrate");
  oled.text(2, 0, " Center Sensor");
  oled.show();
  SW_OK_press();  // รอจนกว่าจะกดปุ่ม OK
  beep(0);
  CalibrateSensorC(20, 200);
  oled.text(0, 0, "Finish Center Sensor");
  oled.text(0, 0, "Press OK caribrate");
  oled.text(1, 0, " Back Sensor");
  oled.show();
  SW_OK_press();  // รอจนกว่าจะกดปุ่ม OK
  beep(0);
  CalibrateSensorB(20, 200);
  oled.clear();
  oled.text(0, 0, "Finish Back Sensor");
  oled.text(2, 0, "Press OK Show Value");
  oled.show();
  SW_OK_press();  // รอจนกว่าจะกดปุ่ม OK
  oled.clear();
  oled.text(0, 0, "  SensorValueMinF");
  oled.text(1, 0, "F0 : %d", MinValue[0]);
  oled.text(2, 0, "F1 : %d", MinValue[1]);
  oled.text(3, 0, "F2 : %d", MinValue[2]);
  oled.text(4, 0, "F3 : %d", MinValue[3]);
  oled.text(5, 0, "F4 : %d", MinValue[4]);
  oled.text(6, 0, "F5 : %d", MinValue[5]);
  oled.text(7, 0, "F6 : %d", MinValue[6]);
  oled.text(1, 10, "F7 : %d", MinValue[7]);

  oled.show();

  SW_OK_press();  // รอจนกว่าจะกดปุ่ม OK
  beep(0);
  oled.clear();
  oled.text(0, 0, "  SensorValueMaxF");
  oled.text(1, 1, "F0 : %d", MaxValue[0]);
  oled.text(2, 1, "F1 : %d", MaxValue[1]);
  oled.text(3, 1, "F2 : %d", MaxValue[2]);
  oled.text(4, 1, "F3 : %d", MaxValue[3]);
  oled.text(5, 1, "F4 : %d", MaxValue[4]);
  oled.text(6, 1, "F5 : %d", MaxValue[5]);
  oled.text(7, 1, "F6 : %d", MaxValue[6]);
  oled.text(1, 12, "F7 : %d", MaxValue[7]);
  oled.show();

  SW_OK_press();  // รอจนกว่าจะกดปุ่ม OK
  oled.clear();
  oled.text(0, 0, "Center SensorMin");
  oled.text(1, 0, "C0 : %d", MinValueC[0]);
  oled.text(2, 0, "C1 : %d", MinValueC[1]);
  oled.text(3, 0, "C2 : %d", MinValueC[2]);
  oled.text(4, 0, "C3 : %d", MinValueC[3]);
  oled.show();

  SW_OK_press();  // รอจนกว่าจะกดปุ่ม OK
  beep(0);
  oled.clear();
  oled.text(0, 0, " Center SensorMax");
  oled.text(1, 1, "F0 : %d", MaxValueC[0]);
  oled.text(2, 1, "F1 : %d", MaxValueC[1]);
  oled.text(3, 1, "F2 : %d", MaxValueC[2]);
  oled.text(4, 1, "F3 : %d", MaxValueC[3]);

  oled.show();
  SW_OK_press();  // รอจนกว่าจะกดปุ่ม OK
  oled.clear();
  oled.text(0, 0, " Back SensorMin");
  oled.text(1, 0, "B0 : %d", MinValueB[0]);
  oled.text(2, 0, "B1 : %d", MinValueB[1]);
  oled.text(3, 0, "B2 : %d", MinValueB[2]);
  oled.text(4, 0, "B3 : %d", MinValueB[3]);
  oled.text(5, 0, "B4 : %d", MinValueB[4]);
  oled.text(6, 0, "B5 : %d", MinValueB[5]);
  oled.text(7, 0, "B6 : %d", MinValueB[6]);
  oled.text(1, 10, "B7 : %d", MinValueB[7]);

  oled.show();

  SW_OK_press();  // รอจนกว่าจะกดปุ่ม OK
  beep(0);
  oled.clear();
  oled.text(0, 0, "  Back SensorMin");
  oled.text(1, 1, "B0 : %d", MaxValueB[0]);
  oled.text(2, 1, "B1 : %d", MaxValueB[1]);
  oled.text(3, 1, "B2 : %d", MaxValueB[2]);
  oled.text(4, 1, "B3 : %d", MaxValueB[3]);
  oled.text(5, 1, "B4 : %d", MaxValueB[4]);
  oled.text(6, 1, "B5 : %d", MaxValueB[5]);
  oled.text(7, 1, "B6 : %d", MaxValueB[6]);
  oled.text(1, 12, "B7 : %d", MaxValueB[7]);
  oled.show();
}

void ShowRead_sumValue_sensor() {
  beep(0);
  int mode = 0;     // เริ่มที่ Front = 0
  int lastSWB = 0;  // ป้องกันกดค้าง
  while (1) {
    // เช็คปุ่ม SW_B() ถ้ามีการกดใหม่
    if (SW_B() && !lastSWB) {
      mode++;
      if (mode >= 2) mode = 0;  // วนกลับเป็น 0
    }
    lastSWB = SW_B();  // บันทึกสถานะปุ่มล่าสุด
    oled.clear();
    if (mode == 0) {
      oled.clear();
      oled.text(0, 0, "Read_sumValue_sensor");
      oled.text(1, 0, "Sum :  : %d", Read_sumValue_sensor());
    } else if (mode == 1) {
      oled.text(0, 0, "Read_sumValue_sensor_back");
      oled.text(1, 0, "Sum :  : %d", Read_sumValue_sensor_back());
    }
    oled.show();
  }
}

char Read_sw_OK() {
  if (SW_OK()) return (1);  //press sw OK
  //else if(digitalRead(18)==0) {digital_sw = 1; return(1);}  //press digital sw
  else return (0);
}
void sw_ok_unpress() {
  while (Read_sw_OK()) { delay(10); }
}
void Wait_sw_ok_press() {
  while (Read_sw_OK() == 0) { delay(10); }
}