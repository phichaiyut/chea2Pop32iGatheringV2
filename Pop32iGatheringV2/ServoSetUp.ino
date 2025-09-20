int servoAngles[6] = { 0, 0, 0, 0, 0, 0 };  // เก็บค่ามุมของเซอร์โวแต่ละตัว
int selectedServo = 0;                      // เซอร์โวที่ถูกเลือก
int servoPin = 1;                           // กำหนดพินเริ่มต้นของเซอร์โว

void setupservo() {
  while (1) {
    if (SW_A()) {                               // ตรวจสอบการกดปุ่ม
      selectedServo = (selectedServo + 1) % 6;  // เลื่อนตำแหน่งเซอร์โวที่เลือก
      servoPin = selectedServo + 1;             // อัปเดตพินเซอร์โว
      delay(500);                               // หน่วงเวลาเล็กน้อยเพื่อป้องกันการอ่านค่าซ้ำ
    }

    int x = knob(180);               // อ่านค่าจาก knob
    servo(servoPin, x);              // ควบคุมเซอร์โวที่พินปัจจุบัน
    servoAngles[selectedServo] = x;  // อัปเดตค่ามุมของเซอร์โว

    oled.clear();
    for (int i = 0; i < 6; i++) {
      if (i == selectedServo) {
        oled.text(i, 1, ">>> Servo %d = %d <<<  ", i + 1, servoAngles[i]);  // ไฮไลต์เซอร์โวที่เลือก
      } else {
        oled.text(i, 1, "  Servo %d = %d   ", i + 1, servoAngles[i]);
      }
    }
    oled.show();
    delay(200);
  }
}

void SERVO(int x, int y, int z){
  servo(1,x);
  servo(2,y);
  servo(3,z);
}
void SERVO(int x, int y, int z,int time){
  servo(1,x);
  servo(2,y);
  servo(3,z);
  MotorStop(time);
}
void SERVO (int x, int y, int z, int time ,int tag )
{
  if(tag == 0) MotorStop(time/2);
  servo(1,x);
  servo(2,y);
  servo(3,z);
  if(tag == 0) MotorStop(time);
}

void Servo_Start()
{
    SERVO(90, 90, 90);
}