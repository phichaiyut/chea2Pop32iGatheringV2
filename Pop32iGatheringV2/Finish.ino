int SW_OK_Status;
#define No 0
#define Yes 1
#define SwitchTime 200  //เวลาในการตรวจสอบการกดสวิชในหน่วย ms

void Finish() {
  long int RunningTime;
  RunningTime = ReadTimer2(); 
  MotorStop();
  beep(0);
  oled.textSize(1);
  oled.clear();
  oled.text(0,0,"   Finish.   ");
  oled.text(2,0,"Running Time.");
  oled.text(4,0,"%l.%l seconds", RunningTime/1000, RunningTime%1000);
  oled.show();                  //แสดงบนหน้าจอ
  while(1){};
}
void FinishWaitOK() {
  long int RunningTime;
  RunningTime = ReadTimer2(); 
  AO();
  beep(1);
  oled.clear();
  oled.textSize(1);
  oled.text(0,0,"   Finish.   ");
  oled.text(2,0,"Running Time.");
  oled.text(4,0,"%l.%l seconds ", RunningTime/1000, RunningTime%1000);
  oled.text(6,0,"  Press SW OK ");
  oled.show();
  Wait_sw_ok_press(); //รอจนกว่าจะกด SW OK
  beep(0);
  oled.text(0,0,"   Running   ");
  oled.show();
}

void StartTimer()  {
  Timer = millis();
}
long int ReadTimer()  {
  return(millis() - Timer);
}
void StartTimer2()  {
  Timer2 = millis();
}
long int ReadTimer2()  {
  return(millis() - Timer2);
}
void StartTimer3()  {
  Timer3 = millis();
}
long int ReadTimer3()  {
  return(millis() - Timer3);
}

void Mode(){

  SW_OK_Status = No;
  while (SW_OK_Status == No) {  // waiting "OK" button
    if (Read_sw_OK()) {
      StartTimer();
      //Mode=Mode0;
      SW_OK_Status = Yes;
      beep(1);
      while (Read_sw_OK()) {  //wait unpress OK button
        if (ReadTimer() >= 2000) {
          beep(2);
          ShowCaliberateRobotSensor();
          SW_OK_Status = No;
        }
      }
    }
    //else //CheckKnobMode();  //เช็คดูว่ามีการปรับค่า knob เพื่อเปลี่ยนโหมดหรือไม่
    if (SW_A()) {
      StartTimer();
      beep(1);
      while (SW_A()) {}                                 //wait unpress SW A button
      if (ReadTimer() >= SwitchTime) { setupservo(); }  //Mode=Mode1;
      else {
        beep(0);
        ShowReadCalibrate();
      }  //Mode=Mode2;
      SW_OK_Status = Yes;
    }
    if (SW_B()) {
      StartTimer();
      beep(1);
      while (SW_B()) {}                                  //wait unpress SW A button
      if (ReadTimer() >= SwitchTime) { Show9Analog(); }  //Mode=Mode3;
      else {
        ShowRead_sumValue_sensor();
      }  //Mode=Mode4;
      SW_OK_Status = Yes;
    }
  }
}