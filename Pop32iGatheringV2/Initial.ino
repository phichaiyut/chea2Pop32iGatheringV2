#define volumesound 2500
int LCh, LTurnSpdL, LTurnSpdR, TurnDelayL;
int RCh, RTurnSpdL, RTurnSpdR, TurnDelayR;
int LineColor = 0;
float PID_Kp, PID_Kd, PID_Kp_Back, PID_Kd_Back,Kp_Degree,Kd_Degree;

void Beep(int time) {
  tone(SPKpin, volumesound);  // ส่งเสียง 1 kHz
  delay(time);
  noTone(SPKpin);      // หยุดเสียง
}

void BZon() {
  tone(SPKpin, volumesound);  // ส่งเสียง 1 kHz
}
void BZoff() {
  noTone(SPKpin);      // หยุดเสียง
}

void TuneMotor(int BaseSpeed) {
  if (BaseSpeed <= 40) {
    LeftBaseSpeed = BaseSpeed - 0;
    RightBaseSpeed = BaseSpeed - 0;
    BackLeftBaseSpeed = BaseSpeed - 0;
    BackRightBaseSpeed = BaseSpeed - 0;
    PID_Kp = 11;  //forward PID
    PID_Kd = 11;

    PID_Kp_Back = 11;  //backward PID
    PID_Kd_Back = 11;

    Kp_Degree = 11;
    Kd_Degree = 11;
  } else if (BaseSpeed <= 50) {
    LeftBaseSpeed = BaseSpeed - 0;
    RightBaseSpeed = BaseSpeed - 0;
    BackLeftBaseSpeed = BaseSpeed - 0;
    BackRightBaseSpeed = BaseSpeed - 0;
    PID_Kp = 14;  //forward PID
    PID_Kd = 14;

    PID_Kp_Back = 14;  //backward PID
    PID_Kd_Back = 14;

    Kp_Degree = 14;
    Kd_Degree = 14;

  } else if (BaseSpeed <= 60) {
    LeftBaseSpeed = BaseSpeed - 0;
    RightBaseSpeed = BaseSpeed - 0;
    BackLeftBaseSpeed = BaseSpeed - 0;
    BackRightBaseSpeed = BaseSpeed - 0;
    PID_Kp = 17;  //forward PID
    PID_Kd = 17;

    PID_Kp_Back = 17;  //backward PID
    PID_Kd_Back = 17;

    Kp_Degree = 17;
    Kd_Degree = 17;

  } else if (BaseSpeed <= 70) {
    LeftBaseSpeed = BaseSpeed - 1;
    RightBaseSpeed = BaseSpeed - 0;
    BackLeftBaseSpeed = BaseSpeed - 0;
    BackRightBaseSpeed = BaseSpeed - 0;
    PID_Kp = 20;  //forward PID
    PID_Kd = 20;

    PID_Kp_Back = 20;  //backward PID
    PID_Kd_Back = 20;

    Kp_Degree = 20;  // Degree PID
    Kd_Degree = 20;

  } else if (BaseSpeed <= 80) {
    LeftBaseSpeed = BaseSpeed - 3;
    RightBaseSpeed = BaseSpeed - 1;
    BackLeftBaseSpeed = BaseSpeed - 0;
    BackRightBaseSpeed = BaseSpeed - 1;
    PID_Kp = 22;  //forward PID
    PID_Kd = 22;

    PID_Kp_Back = 22;  //backward PID
    PID_Kd_Back = 22;

    Kp_Degree = 22;  // Degree PID
    Kd_Degree = 22;

  } else if (BaseSpeed <= 90) {
    LeftBaseSpeed = BaseSpeed - 3;
    RightBaseSpeed = BaseSpeed - 3;
    BackLeftBaseSpeed = BaseSpeed - 0;
    BackRightBaseSpeed = BaseSpeed - 1;
    PID_Kp = 25;  //forward PID
    PID_Kd = 25;

    PID_Kp_Back = 25;  //backward PID
    PID_Kd_Back = 25;

    Kp_Degree = 25;  // Degree PID
    Kd_Degree = 25;

  } else if (BaseSpeed <= 100) {
    LeftBaseSpeed = BaseSpeed - 4;
    RightBaseSpeed = BaseSpeed - 3;
    BackLeftBaseSpeed = BaseSpeed - 0;
    BackRightBaseSpeed = BaseSpeed - 0;
    PID_Kp = 28;  //forward PID
    PID_Kd = 28;

    PID_Kp_Back = 28;  //backward PID
    PID_Kd_Back = 31;

    Kp_Degree = 28;  // Degree PID
    Kd_Degree = 28;
  } else if (BaseSpeed <= 110) {
    LeftBaseSpeed = BaseSpeed - 1;
    RightBaseSpeed = BaseSpeed - 2;
    BackLeftBaseSpeed = BaseSpeed - 0;
    BackRightBaseSpeed = BaseSpeed - 0;
    PID_Kp = 31;  //forward PID
    PID_Kd = 31;

    PID_Kp_Back = 31;  //backward PID
    PID_Kd_Back = 31;

    Kp_Degree = 31;  // Degree PID
    Kd_Degree = 31;

  } else if (BaseSpeed <= 120) {
    LeftBaseSpeed = BaseSpeed - 0;
    RightBaseSpeed = BaseSpeed - 0;

    BackLeftBaseSpeed = BaseSpeed - 0;
    BackRightBaseSpeed = BaseSpeed - 0;
    PID_Kp = 34;  //forward PID
    PID_Kd = 34;

    PID_Kp_Back = 34;  //backward PID
    PID_Kd_Back = 34;

    Kp_Degree = 34;  // Degree PID
    Kd_Degree = 34;

  } else if (BaseSpeed <= 130) {
    LeftBaseSpeed = BaseSpeed - 0;
    RightBaseSpeed = BaseSpeed - 2;
    BackLeftBaseSpeed = BaseSpeed - 0;
    BackRightBaseSpeed = BaseSpeed - 0;
    PID_Kp = 37;  //forward PID
    PID_Kd = 37;

    PID_Kp_Back = 37;  //backward PID
    PID_Kd_Back = 37;

    Kp_Degree = 37;  // Degree PID
    Kd_Degree = 37;

  } else if (BaseSpeed <= 140) {
    LeftBaseSpeed = BaseSpeed - 0;
    RightBaseSpeed = BaseSpeed - 0;
    BackLeftBaseSpeed = BaseSpeed - 0;
    BackRightBaseSpeed = BaseSpeed - 0;
    PID_Kp = 40;  //forward PID
    PID_Kd = 40;

    PID_Kp_Back = 40;  //backward PID
    PID_Kd_Back = 40;

    Kp_Degree = 40;  // Degree PID
    Kd_Degree = 40;

  } else if (BaseSpeed <= 150) {
    LeftBaseSpeed = BaseSpeed - 0;
    RightBaseSpeed = BaseSpeed - 0;
    BackLeftBaseSpeed = BaseSpeed - 0;
    BackRightBaseSpeed = BaseSpeed - 0;
    PID_Kp = 42;  //forward PID
    PID_Kd = 42;

    PID_Kp_Back = 42;  //backward PID
    PID_Kd_Back = 42;

    Kp_Degree = 42;  // Degree PID
    Kd_Degree = 42;

  } else if (BaseSpeed <= 160) {
    LeftBaseSpeed = BaseSpeed - 0;
    RightBaseSpeed = BaseSpeed - 0;
    BackLeftBaseSpeed = BaseSpeed - 0;
    BackRightBaseSpeed = BaseSpeed - 0;
    PID_Kp = 45;  //forward PID
    PID_Kd = 45;

    PID_Kp_Back = 45;  //backward PID
    PID_Kd_Back = 45;

    Kp_Degree = 45;  // Degree PID
    Kd_Degree = 45;

  } else if (BaseSpeed <= 170) {
    LeftBaseSpeed = BaseSpeed - 0;
    RightBaseSpeed = BaseSpeed - 0;
    BackLeftBaseSpeed = BaseSpeed - 0;
    BackRightBaseSpeed = BaseSpeed - 0;
    PID_Kp = 48;  //forward PID
    PID_Kd = 48;

    PID_Kp_Back = 48;  //backward PID
    PID_Kd_Back = 48;

    Kp_Degree = 48;  // Degree PID
    Kd_Degree = 48;

  } else if (BaseSpeed <= 180) {
    LeftBaseSpeed = BaseSpeed - 0;
    RightBaseSpeed = BaseSpeed - 0;
    BackLeftBaseSpeed = BaseSpeed - 0;
    BackRightBaseSpeed = BaseSpeed - 0;
    PID_Kp = 51;  //forward PID
    PID_Kd = 51;

    PID_Kp_Back = 51;  //backward PID
    PID_Kd_Back = 51;

    Kp_Degree = 51;  // Degree PID
    Kd_Degree = 51;

  } else if (BaseSpeed <= 190) {
    LeftBaseSpeed = BaseSpeed - 3;
    RightBaseSpeed = BaseSpeed - 1;
    BackLeftBaseSpeed = BaseSpeed - 0;
    BackRightBaseSpeed = BaseSpeed - 0;
    PID_Kp = 54;  //forward PID
    PID_Kd = 54;

    PID_Kp_Back = 54;  //backward PID
    PID_Kd_Back = 54;

    Kp_Degree = 54;  // Degree PID
    Kd_Degree = 54;

  } else if (BaseSpeed <= 200) {
    LeftBaseSpeed = BaseSpeed - 0;
    RightBaseSpeed = BaseSpeed - 0;
    BackLeftBaseSpeed = BaseSpeed - 0;
    BackRightBaseSpeed = BaseSpeed - 0;
    PID_Kp = 57;  //forward PID
    PID_Kd = 57;

    PID_Kp_Back = 57;  //backward PID
    PID_Kd_Back = 57;

    Kp_Degree = 57;  // Degree PID
    Kd_Degree = 57;

  } else if (BaseSpeed <= 210) {
    LeftBaseSpeed = BaseSpeed - 0;
    RightBaseSpeed = BaseSpeed - 1;
    BackLeftBaseSpeed = BaseSpeed - 0;
    BackRightBaseSpeed = BaseSpeed - 0;
    PID_Kp = 60;  //forward PID
    PID_Kd = 60;

    PID_Kp_Back = 60;  //backward PID
    PID_Kd_Back = 60;

    Kp_Degree = 60;  // Degree PID
    Kd_Degree = 60;

  } else if (BaseSpeed <= 220) {
    LeftBaseSpeed = BaseSpeed - 0;
    RightBaseSpeed = BaseSpeed - 0;
    BackLeftBaseSpeed = BaseSpeed - 0;
    BackRightBaseSpeed = BaseSpeed - 0;
    PID_Kp = 62;  //forward PID
    PID_Kd = 62;

    PID_Kp_Back = 62;  //backward PID
    PID_Kd_Back = 62;

    Kp_Degree = 62;  // Degree PID
    Kd_Degree = 62;

  } else if (BaseSpeed <= 230) {
    LeftBaseSpeed = BaseSpeed - 0;
    RightBaseSpeed = BaseSpeed - 0;
    BackLeftBaseSpeed = BaseSpeed - 0;
    BackRightBaseSpeed = BaseSpeed - 0;
    PID_Kp = 65;  //forward PID
    PID_Kd = 65;

    PID_Kp_Back = 65;  //backward PID
    PID_Kd_Back = 65;

    Kp_Degree = 65;  // Degree PID
    Kd_Degree = 65;

  } else if (BaseSpeed <= 240) {
    LeftBaseSpeed = BaseSpeed - 0;
    RightBaseSpeed = BaseSpeed - 0;
    BackLeftBaseSpeed = BaseSpeed - 0;
    BackRightBaseSpeed = BaseSpeed - 0;
    PID_Kp = 68;  //forward PID
    PID_Kd = 68;

    PID_Kp_Back = 68;  //backward PID
    PID_Kd_Back = 68;

    Kp_Degree = 68;  // Degree PID
    Kd_Degree = 68;
  } else {
    LeftBaseSpeed = BaseSpeed - 0;
    RightBaseSpeed = BaseSpeed - 0;
    BackLeftBaseSpeed = BaseSpeed - 0;
    BackRightBaseSpeed = BaseSpeed - 0;
    PID_Kp = 72;  //forward PID
    PID_Kd = 72;

    PID_Kp_Back = 72;  //backward PID
    PID_Kd_Back = 72;

    Kp_Degree = 72;  // Degree PID
    Kd_Degree = 72;
  }
}

void TrackLineColor(int Col) {
  LineColor = Col;
}