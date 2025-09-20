bool CalErrorGyro(int Degree)
{
  if(getIMU()) 
  {
    Error = pvYaw-Degree;
    if(Error>180) Error = Error-360;
    else if(Error<-180) Error = Error+360;
    Error = Error/5;
    return true;
  }
  else return false; 
}
bool CalErrorGyroBack(int Degree)
{
  if(getIMU()) 
  {
    Error = Degree-pvYaw;
    if(Error>180) Error = Error-360;
    else if(Error<-180) Error = Error+360;
    Error = Error/5;
    return true;
  }
  return false;
}

void TracDegreeSpeedTime(int Speed, float Kp, float Kd,int Degree ,int Time) 
{  
  zeroYaw();
  CalErrorGyro(Degree);
  while(ReadTimer()<Time)
  {
    TracPID(Speed, Kp, Kd);
    StartTimer3();
    while((ReadTimer3()<10))
    {
      CalErrorGyro(Degree);
    }
  }
  
}
void TracDegreeSpeedTimeBack(int Speed, float Kp, float Kd,int Degree ,int Time) 
{  
  Error = 0;
  PreError = 0;
  zeroYaw();
  StartTimer();
  CalErrorGyroBack(Degree);
  while(ReadTimer()<Time)
  {
    TracPIDBack(Speed, Kp, Kd);
    StartTimer3();
    while((ReadTimer3()<10))
    {
      CalErrorGyroBack(Degree);
    }
  }
  
}


void TracDegreeSpeedTime(int Speed ,int Degree ,int Time) 
{  
  zeroYaw();
  CalErrorGyro(Degree);
  while(ReadTimer()<Time)
  {
    TracPID(Speed);
    StartTimer3();
    while((ReadTimer3()<10))
    {
      CalErrorGyro(Degree);
    }
  }
  
}
void TracDegreeSpeedTimeBack(int Speed ,int Degree ,int Time) 
{  
  Error = 0;
  PreError = 0;
  zeroYaw();
  StartTimer();
  CalErrorGyroBack(Degree);
  while(ReadTimer()<Time)
  {
    TracPIDBack(Speed);
    StartTimer3();
    while((ReadTimer3()<10))
    {
      CalErrorGyroBack(Degree);
    }
  }
  
}