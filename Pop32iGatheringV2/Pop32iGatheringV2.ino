#include <POP32.h>
#include <Adafruit_MCP3008.h>
#define NUM_SENSORS 8
#define SR 500
int MinValue[NUM_SENSORS];
int MaxValue[NUM_SENSORS];
int MinValueB[NUM_SENSORS];
int MaxValueB[NUM_SENSORS];
int MinValueC[4];
int MaxValueC[4];

Adafruit_MCP3008 adc1;
Adafruit_MCP3008 adc2;
uint8_t sck = PA4;
uint8_t miso = PA3;
uint8_t mosi = PA2;
uint8_t ssf = PA0;
uint8_t ssb = PA1;

int LastError, LastErrorB,Error,PreError,PreError_Degree,PreError_Degree_Back;
unsigned short distt = 0;
long Timer, Timer2, Timer3;
int LeftBaseSpeed, RightBaseSpeed, BackLeftBaseSpeed, BackRightBaseSpeed;
int tct, bct, tspd, delayTurn;
int pvYaw;  // เปลี่ยนชนิดตัวแปรจาก float → int
uint8_t rxCnt = 0, rxBuf[8];


void setup() {
  SERVO( 175, 50, 150); //เซอร์โวเริ่มต้น
  Beep(100);
  delay(100);
  Beep(100);
  beginADC();
  Serial.begin(115200);
  InitSerial1();
  zeroYaw();
  SensorValueF(217, 105, 173, 90, 143, 183, 258, 157, 885, 900, 900, 900, 900, 920, 930, 920);  //ค่าแสง
  SensorValueC(65, 60, 80, 81, 750, 730, 790, 720);                                              //ค่าแสง
  SensorValueB(75, 70, 70, 70, 70, 80, 75, 75, 700, 800, 750,700, 700, 800, 800, 800);  //ค่าแสง

  MODEPidStatus(0, 255, -120);  //โหมดวิ่ง PID MODEPidStatus(โหมด, ความเร็วสูงสุด, ความเร็วต่ำสุด);

  TurnSpeedLeft(2, 120, 120, 40);   // ค่าเลี้ยวซ้าย TurnSpeedLeft(มอเตอร์ซ้าย, มอเตอร์ขวา, เวลาเลี้ยวที่พ้นเส้นเดิม);
  TurnSpeedRight(5, 120, 120, 40);  // ค่าเลี้ยวขวา TurnSpeedRight(มอเตอร์ซ้าย, มอเตอร์ขวา, เวลาเลี้ยวที่พ้นเส้นเดิม);
  SetCenterSpeed(120);              //ความเร็วในการวิ่งเข้าเซ็นเซอร์กลาง
  TrackLineColor(0);                //สีของเส้น 1 = ขาว , 0 = ดำ

  //CaliberateRobotSensor() ;  //Serial Caliberate
  // SerialSensor();  // Serial Monitor ค่าของ Sensor
  // SerialCalibrate();  // Serial Monitor ค่าของ Sensor ที่ Calibrate แล้ว

  ShowStart();  //แสดงหน้าจอ
  Mode();       //ปุ่มกดเริ่ม
  StartRound();
  //SW_OK_press();        // รอจนกว่าจะกดปุ่ม OK
  Beep(300);
  StartTimer2();



  //__________________________________วางโค้ดใหม่หลังจากนี้บรรทัดนี้ทั้งหมด______________________________________________________________________
  // BackwardSpeedTime(100, 1000); //ถอยหลังตรง BackwardSpeedTime(ความเร็วมอเตอร์,เวลาที่ใช้);

// Cube1();
   Mission();
 

  //____________________________________ห้ามวางโค้ดหลังจากบรรทัดนี้____________________________________________________________________________


}  //_________________ปีกกาตัวนี้ห้ามลบ

void loop() {
  Finish();  // หยุดการทำงานมอเตอร์
}
