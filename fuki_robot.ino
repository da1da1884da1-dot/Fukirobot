#include <Dynamixel2Arduino.h> 
#define SENSOR_PIN      
A0     
#define LED_PIN         
#define DXL_SERIAL      
#define DEBUG_SERIAL    
const uint8_t DXL_ID = 2;       
0      
Serial1  
Serial 
const float DXL_PROTOCOL_VERSION = 2.0; 
// 角度設定 
int position_0 = 0;      
// 0 度 
int position_90 = 1024;  //90 度 
 
// 騒音の一定ライン 
int threshold = 80; 
 
Dynamixel2Arduino dxl(DXL_SERIAL, -1);  
using namespace ControlTableItem; 
 
void setup() { 
  DEBUG_SERIAL.begin(9600); 
  pinMode(SENSOR_PIN, INPUT); 
  pinMode(LED_PIN, OUTPUT); 
//モーターの設定 
  dxl.begin(57600); 
  dxl.setPortProtocolVersion(DXL_PROTOCOL_VERSION); 
  dxl.ping(DXL_ID); 
  dxl.torqueOn(DXL_ID); 
 
  // 安全対策 
  dxl.writeControlTableItem(PROFILE_VELOCITY, DXL_ID, 30); 
   
  // 最初に0度へ移動 
  dxl.setGoalPosition(DXL_ID, position_0); 
 
  DEBUG_SERIAL.println("System Ready. Waiting for sound..."); 
 
//起動確認でLEDを1度点灯 
  digitalWrite(LED_PIN, HIGH); 
  delay(200); 
  digitalWrite(LED_PIN, LOW); 
} 
 
void loop() { 
  //音量測定 
  int volume = getPeakToPeak(); 
   
  //音が基準を超えたらアクション 
  if (volume > threshold) { 
    DEBUG_SERIAL.println("LOUD NOISE! -> Action!"); 
    digitalWrite(LED_PIN, HIGH); 
    dxl.setGoalPosition(DXL_ID, position_90); 
    delay(3000); 
 
    dxl.setGoalPosition(DXL_ID, position_0); 
    digitalWrite(LED_PIN, LOW); 
     
    delay(5000);  
  } 
} 
 
// 音量測定関数 
int getPeakToPeak() { 
  unsigned long startMillis = millis(); 
  int signalMax = 0; 
  int signalMin = 1023; 
  while (millis() - startMillis < 50) { 
    int sample = analogRead(SENSOR_PIN); 
    if (sample < 1024) { 
      if (sample > signalMax) signalMax = sample; 
      if (sample < signalMin) signalMin = sample; 
    } 
  } 
  return signalMax - signalMin; 
}