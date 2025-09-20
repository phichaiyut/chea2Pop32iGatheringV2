void Cube1() {
  TrackCrossC(70, 28, 28, 'l', 100);     // ใช้เซนเซอร์คู่ขวาในการนับแยก
  TrackCrossC(70, 28, 28, 's', 100);     // ใช้เซนเซอร์คู่ขวาในการนับแยก
  TrackCrossC(70, 28, 28, 'f', 100);     // ใช้เซนเซอร์คู่ขวาในการนับแยก



}

void Cube2() {
   
  // MotorSensorB_Degree(-70, 3, 0);  //MotorSensorB_Degree(ความเร็ว,KP,KD, เซนเซอร์,องศา);
  //   BackwardSpeedTime(70, 300); //ถอยหลังตรง BackwardSpeedTime(ความเร็วมอเตอร์,เวลาที่ใช้);
  // MotorSensorB_Degree(-70, 3, 0);  //MotorSensorB_Degree(ความเร็ว,KP,KD, เซนเซอร์,องศา);
  //     BackwardSpeedTime(70, 300); //ถอยหลังตรง BackwardSpeedTime(ความเร็วมอเตอร์,เวลาที่ใช้);
 

 
  // SpinLeftDegree(100, 180, 0);  //SpinLeftDegree(ความเร็ว, องศา, 0); //เลี้ยวซ้ายใช้เข็มทิศ Degree 0-359
  // MotorSensorF_Degree(100, 3,0); //MotorSensorF_Degree(ความเร็ว, เซนเซอร์,องศา);
  //  SpinRightDegree(80, 13, 2); //SpinRightDegree(ความเร็ว, องศา, 0); ////เลี้ยวขวาใช้เข็มทิศ 0-359

  // // TrackCrossC(70, 28, 28, 's',100);  // ใช้เซนเซอร์คู่ขวาในการนับแยก
  // TrackCrossR(70, 28, 28, 'r',100);  // ใช้เซนเซอร์คู่ขวาในการนับแยก
  // MotorStop(200);
  //     TrackTime(100, 28, 28,450);   // PID ด้วยเวลา TrackTime(Speed, Kp , Kd, เวลา); >> 1000 = 1 วินาที

  // TrackCrossR(60, 28, 28, 'r',100);  // ใช้เซนเซอร์คู่ขวาในการนับแยก
  //  TrackCrossL(70, 28, 28, 'f',100);  // ใช้เซนเซอร์คู่ขวาในการนับแยก
  //   SERVO(60, 50, 150);                     //SERVO(ยกวาง, ซ้าย, ขวา);

  //    TrackCrossC(70, 28, 28, 'R',120);  // ใช้เซนเซอร์คู่ขวาในการนับแยก
  //    TrackCrossC(70, 28, 28, 'L',120);  // ใช้เซนเซอร์คู่ขวาในการนับแยก

  // TrackTime(40, 28, 28,800);   // PID ด้วยเวลา TrackTime(Speed, Kp , Kd, เวลา); >> 1000 = 1 วินาที
  // SERVO(60, 125, 50, 300);                //SERVO(ยกวาง, ซ้าย, ขวา, เวลาที่ใช้คีบ);

  // SpinRightDegree(80, 180, 2); //SpinRightDegree(ความเร็ว, องศา, 0); ////เลี้ยวขวาใช้เข็มทิศ 0-359
  // BackwardSpeedTime(70, 400); //ถอยหลังตรง BackwardSpeedTime(ความเร็วมอเตอร์,เวลาที่ใช้);
  // TrackCrossC(60, 28, 28, 'R',120);  // ใช้เซนเซอร์คู่ขวาในการนับแยก
  // TrackCrossC(70, 28, 28, 'L',180);  // ใช้เซนเซอร์คู่ขวาในการนับแยก
  //    TrackCrossC(70, 28, 28, 'f',120);  // ใช้เซนเซอร์คู่ขวาในการนับแยก

  // TrackCrossC(80, 33, 33, 'l', 100);  // ใช้เซนเซอร์คู่ขวาในการนับแยก
  //    TrackTime(100, 28, 35,450);   // PID ด้วยเวลา TrackTime(Speed, Kp , Kd, เวลา); >> 1000 = 1 วินาที

  // TrackCrossC(60, 33, 33, 'l', 100);  // ใช้เซนเซอร์คู่ขวาในการนับแยก
  // TrackCrossC(60, 33, 33, 's', 100);  // ใช้เซนเซอร์คู่ขวาในการนับแยก
  // ForwardSpeedTime(70, 200);          //เดินหน้าตรง ForwardSpeedTime(ความเร็วมอเตอร์,เวลาที่ใช้);
  // MotorSensorF_Degree(100, 3, 0);  //MotorSensorF_Degree(ความเร็ว, เซนเซอร์,องศา);
  // MotorSensorF_Degree(100, 3, 0);  //MotorSensorF_Degree(ความเร็ว, เซนเซอร์,องศา);
  //  SERVO(60, 50, 150, 300);                //SERVO(ยกวาง, ซ้าย, ขวา, เวลาที่ใช้คีบ);



 }



void Cube3() {

//   BackwardSpeedTime(70, 500); //ถอยหลังตรง BackwardSpeedTime(ความเร็วมอเตอร์,เวลาที่ใช้);
//   SpinRightDegree(80, 180, 2); //SpinRightDegree(ความเร็ว, องศา, 0); ////เลี้ยวขวาใช้เข็มทิศ 0-359
//   ForwardSpeedTime(70, 200); //เดินหน้าตรง ForwardSpeedTime(ความเร็วมอเตอร์,เวลาที่ใช้);

//   MotorSensorF_Degree(100, 3, 0);  //MotorSensorF_Degree(ความเร็ว, เซนเซอร์,องศา);
//    SERVO(175, 50, 150, 300);                //SERVO(ยกวาง, ซ้าย, ขวา, เวลาที่ใช้คีบ);

//   TrackCrossC(60, 33, 33, 'R', 100);  // ใช้เซนเซอร์คู่ขวาในการนับแยก
//      TrackTime(100, 28, 35,450);   // PID ด้วยเวลา TrackTime(Speed, Kp , Kd, เวลา); >> 1000 = 1 วินาที

//   TrackCrossC(60, 33, 33, 'R', 100);  // ใช้เซนเซอร์คู่ขวาในการนับแยก

//   TrackCrossC(90, 33, 33, 'f', 100);  // ใช้เซนเซอร์คู่ขวาในการนับแยก
// TrackCrossC(70, 28, 28, 'R',120);  // ใช้เซนเซอร์คู่ขวาในการนับแยก
//      TrackCrossC(70, 28, 28, 'L',120);  // ใช้เซนเซอร์คู่ขวาในการนับแยก
// TrackCrossC(70, 28, 28, 'R',120);  // ใช้เซนเซอร์คู่ขวาในการนับแยก
// TrackCrossC(70, 28, 28, 'L',120);  // ใช้เซนเซอร์คู่ขวาในการนับแยก
//      SERVO(60, 50, 150, 300);                //SERVO(ยกวาง, ซ้าย, ขวา, เวลาที่ใช้คีบ);
//   TrackTime(90, 30, 30,1200);   // PID ด้วยเวลา TrackTime(Speed, Kp , Kd, เวลา); >> 1000 = 1 วินาที
//   SERVO(60, 125, 50, 300);                //SERVO(ยกวาง, ซ้าย, ขวา, เวลาที่ใช้คีบ);

//   SpinRightDegree(80, 180, 2); //SpinRightDegree(ความเร็ว, องศา, 0); ////เลี้ยวขวาใช้เข็มทิศ 0-359
 
//   // TrackTime(90, 30, 30,500);   // PID ด้วยเวลา TrackTime(Speed, Kp , Kd, เวลา); >> 1000 = 1 วินาที
// TrackCrossR(70, 30, 30, 'R',120);  // ใช้เซนเซอร์คู่ขวาในการนับแยก
// TrackCrossC(80, 30, 30, 'L',120);  // ใช้เซนเซอร์คู่ขวาในการนับแยก
// TrackCrossC(70, 30, 30, 'R',120);  // ใช้เซนเซอร์คู่ขวาในการนับแยก
// TrackCrossC(70, 30, 30, 'L',120);  // ใช้เซนเซอร์คู่ขวาในการนับแยก

// TrackCrossC(100, 30, 35, 'f',120);  // ใช้เซนเซอร์คู่ขวาในการนับแยก
//   TrackCrossC(80, 33, 33, 'l', 100);  // ใช้เซนเซอร์คู่ขวาในการนับแยก
//      TrackTime(100, 28, 28,450);   // PID ด้วยเวลา TrackTime(Speed, Kp , Kd, เวลา); >> 1000 = 1 วินาที

//   TrackCrossC(60, 33, 33, 'l', 100);  // ใช้เซนเซอร์คู่ขวาในการนับแยก
//   TrackCrossC(60, 33, 33, 's', 100);  // ใช้เซนเซอร์คู่ขวาในการนับแยก
//   ForwardSpeedTime(70, 200); //เดินหน้าตรง ForwardSpeedTime(ความเร็วมอเตอร์,เวลาที่ใช้);
//   MotorSensorF_Degree(100, 3,0); //MotorSensorF_Degree(ความเร็ว, เซนเซอร์,องศา);
//    SERVO(60, 50, 150);                     //SERVO(ยกวาง, ซ้าย, ขวา);


// }

// void Cube4() {
//     BackwardSpeedTime(70, 200); //ถอยหลังตรง BackwardSpeedTime(ความเร็วมอเตอร์,เวลาที่ใช้);
//   SpinRightDegree(60, 180, 2); //SpinRightDegree(ความเร็ว, องศา, 0); ////เลี้ยวขวาใช้เข็มทิศ 0-359
//   MotorSensorF_Degree(100, 3,0); //MotorSensorF_Degree(ความเร็ว, เซนเซอร์,องศา);
//   TrackCrossR(70, 28, 28, 'r',100);  // ใช้เซนเซอร์คู่ขวาในการนับแยก
//   TrackCrossR(70, 28, 28, 'r',100);  // ใช้เซนเซอร์คู่ขวาในการนับแยก
//    SERVO(175, 50, 150);                     //SERVO(ยกวาง, ซ้าย, ขวา);
  
//   TrackCrossC(70, 28, 28, 'l',100);  // ใช้เซนเซอร์คู่ขวาในการนับแยก
  
//   TrackCrossC(70, 28, 28, 'r',100);  // ใช้เซนเซอร์คู่ขวาในการนับแยก
//   TrackCrossC(70, 28, 28, 'l',100);  // ใช้เซนเซอร์คู่ขวาในการนับแยก
//   TrackCrossC(70, 28, 28, 'r',100);  // ใช้เซนเซอร์คู่ขวาในการนับแยก
//    TrackTime(100, 28, 34,300);   // PID ด้วยเวลา TrackTime(Speed, Kp , Kd, เวลา); >> 1000 = 1 วินาที
//   TrackCrossC(60, 30, 30, 'r',100);  // ใช้เซนเซอร์คู่ขวาในการนับแยก

//   // TrackCrossC(100, 33, 35, 'f',100);  // ใช้เซนเซอร์คู่ขวาในการนับแยก
//   TrackTime(100, 33, 35,3100);   // PID ด้วยเวลา TrackTime(Speed, Kp , Kd, เวลา); >> 1000 = 1 วินาที
//    SERVO(60, 50, 150);                     //SERVO(ยกวาง, ซ้าย, ขวา);
//   TrackTime(40, 33, 35,1300);   // PID ด้วยเวลา TrackTime(Speed, Kp , Kd, เวลา); >> 1000 = 1 วินาที
//   SERVO(60, 125, 50, 300);                //SERVO(ยกวาง, ซ้าย, ขวา, เวลาที่ใช้คีบ);
//   TrackCrossC(60, 28, 28, 'f',100);  // ใช้เซนเซอร์คู่ขวาในการนับแยก

//   TrackCrossC(70, 28, 28, 's',100);  // ใช้เซนเซอร์คู่ขวาในการนับแยก
  
//   SpinRightDegree(100, 24, 2); //SpinRightDegree(ความเร็ว, องศา, 0); ////เลี้ยวขวาใช้เข็มทิศ 0-359
 
//   ForwardSpeedTime(70, 200); //เดินหน้าตรง ForwardSpeedTime(ความเร็วมอเตอร์,เวลาที่ใช้);
  
//   MotorSensorF_Degree(100, 3,0); //MotorSensorF_Degree(ความเร็ว, เซนเซอร์,องศา);
//   MotorSensorF_Degree(100, 3,0); //MotorSensorF_Degree(ความเร็ว, เซนเซอร์,องศา);
//    SERVO(60, 50, 150);                     //SERVO(ยกวาง, ซ้าย, ขวา);
//     BackwardSpeedTime(70, 250); //ถอยหลังตรง BackwardSpeedTime(ความเร็วมอเตอร์,เวลาที่ใช้);
//   SpinRightDegree(80, 180, 2); //SpinRightDegree(ความเร็ว, องศา, 0); ////เลี้ยวขวาใช้เข็มทิศ 0-359
//     BackwardSpeedTime(70, 300); //ถอยหลังตรง BackwardSpeedTime(ความเร็วมอเตอร์,เวลาที่ใช้);
  
//   MotorSensorF_Degree(100, 3,0); //MotorSensorF_Degree(ความเร็ว, เซนเซอร์,องศา);
//   MotorSensorF_Degree(100, 3,0); //MotorSensorF_Degree(ความเร็ว, เซนเซอร์,องศา);
//   MotorSensorF_Degree(100, 3,0); //MotorSensorF_Degree(ความเร็ว, เซนเซอร์,องศา);
//   SpinLeftDegree(100, 24, 0);  //SpinLeftDegree(ความเร็ว, องศา, 0); //เลี้ยวซ้ายใช้เข็มทิศ Degree 0-359

//   ForwardSpeedTime(70, 350); //เดินหน้าตรง ForwardSpeedTime(ความเร็วมอเตอร์,เวลาที่ใช้);
//   TrackCrossC(60, 28, 28, 'l',100);  // ใช้เซนเซอร์คู่ขวาในการนับแยก

//   TrackCrossC(100, 32, 35, 'f',100);  // ใช้เซนเซอร์คู่ขวาในการนับแยก

//   TrackCrossC(90, 32, 35, 'R',100);  // ใช้เซนเซอร์คู่ขวาในการนับแยก
//   TrackCrossC(60, 32, 35, 'f',100);  // ใช้เซนเซอร์คู่ขวาในการนับแยก
//   TrackCrossC(60, 32, 35, 'r',100);  // ใช้เซนเซอร์คู่ขวาในการนับแยก

//   TrackCrossC(100, 35, 38, 'f',100);  // ใช้เซนเซอร์คู่ขวาในการนับแยก
//   ForwardSpeedTime(70, 540); //เดินหน้าตรง ForwardSpeedTime(ความเร็วมอเตอร์,เวลาที่ใช้);

}

void Cube5() {
}

void Cube6() {
}

void Cube7() {
}

void FINISH() {
}