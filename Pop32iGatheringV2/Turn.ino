void TurnSpeedLeft(int ch, int l, int r, int de) {
  LCh = ch;
  LTurnSpdL = l;
  LTurnSpdR = r;
  TurnDelayL = de;
}

void TurnSpeedRight(int ch, int l, int r, int de) {
  RCh = ch;
  RTurnSpdL = l;
  RTurnSpdR = r;
  TurnDelayR = de;
}

void TurnLeft() {
  Motor(-LTurnSpdL, LTurnSpdR);
  delay(TurnDelayL);

  while (1) {
    Motor(-LTurnSpdL, LTurnSpdR);
    ReadCalibrateF();
    if (F[LCh] <= 500) {
      break;
    }
  }
  while (1) {
    Motor(-LTurnSpdL, LTurnSpdR);
    ReadCalibrateF();
    if (F[LCh] >= 500) {
      Motor(LTurnSpdL, -LTurnSpdR);
      MotorStop();
      break;
    }
  }
}
void TurnRight() {
  Motor(RTurnSpdL, -RTurnSpdR);
  delay(TurnDelayR);
  while (1) {
    Motor(RTurnSpdL, -RTurnSpdR);
    ReadCalibrateF();
    if (F[RCh] <= 500) {
      break;
    }
  }
  while (1) {
    Motor(RTurnSpdL, -RTurnSpdR);
    ReadCalibrateF();
    if (F[RCh] >= 500) {
      Motor(-RTurnSpdL, RTurnSpdR);
      delay(30);
      MotorStop();
      break;
    }
  }
}

void TurnLeft(int Ch, int Speed) {
  Motor(-Speed, Speed);
  delay(TurnDelayL);
  while (1) {
    Motor(-Speed, Speed);
    ReadCalibrateF();
    if (F[Ch] <= 500) {
      break;
    }
  }
  while (1) {
    Motor(-Speed, Speed);
    ReadCalibrateF();
    if (F[Ch] >= 500) {
      Motor(Speed, -Speed);
      delay(50);
      MotorStop();
      break;
    }
  }
}
void TurnRight(int Ch, int Speed) {
  Motor(Speed, -Speed);
  delay(TurnDelayR);
  while (1) {
    Motor(Speed, -Speed);
    ReadCalibrateF();
    if (F[Ch] <= 500) {
      break;
    }
  }
  while (1) {
    Motor(Speed, -Speed);
    ReadCalibrateF();
    if (F[Ch] >= 500) {
      Motor(-Speed, Speed);
      delay(50);
      MotorStop();
      break;
    }
  }
}



void SpinLeft(int Speed, int Time) {
  MotorStop(50);
  Motor(-Speed, Speed);
  delay(Time);
  MotorStop(50);
}
void SpinRight(int Speed, int Time) {
  MotorStop(50);
  Motor(Speed, -Speed);
  delay(Time);
  MotorStop(50);
}
void TurnLeftSpeedTime(int Speed, int Time) {
  MotorStop(50);
  Motor(0, Speed);
  delay(Time);
  MotorStop(50);
}
void TurnRightSpeedTime(int Speed, int Time) {
  MotorStop(50);
  Motor(Speed, 0);
  delay(Time);
  MotorStop(50);
}