#include "FastIMU.h"
#include <Wire.h>
#include "Mouse.h"

#define IMU_ADDRESS 0x68
#define PERFORM_CALIBRATION
MPU6500 IMU;

calData calib = { 0 };
AccelData accelData;
GyroData gyroData;

int leftbut;
int rightbut;
int cluth;
int sensa = 4;
int sensay = 5;
int placex;
int placey;

void setup() {
  Wire.begin();
  Serial.begin(115200);
  pinMode(2,INPUT_PULLUP);
  pinMode(3,INPUT_PULLUP);
  pinMode(9,INPUT_PULLUP);
  IMU.init(calib,IMU_ADDRESS);
  Mouse.begin();
    
}

void loop() {
  leftbut = digitalRead(3);
  rightbut = digitalRead(2);
  cluth = digitalRead(9);
  IMU.update();
  IMU.getGyro(&gyroData);
  IMU.getAccel(&accelData);

  if (abs(accelData.accelX)>abs(accelData.accelY) and abs(accelData.accelX)>abs(accelData.accelZ)){
  // Serial.print("x");
    if (abs(gyroData.gyroX) > 2.5){
      placex = gyroData.gyroX / sensa;
    }
    if (abs(gyroData.gyroZ) > 2.5){
      placey = gyroData.gyroZ / sensay;
    }
  
      // Serial.print("placex");
      // Serial.println(placex);
      // Serial.print("placey");
      // Serial.println(placey);
  }
  else{
    if (abs(accelData.accelZ)>abs(accelData.accelX) and abs(accelData.accelZ)>abs(accelData.accelY)){
      // Serial.print("z");
      if (abs(gyroData.gyroZ) > 2.5){
        placex = -gyroData.gyroZ / sensa;
      }
      if (abs(gyroData.gyroX) > 2){
        placey = gyroData.gyroX / sensay;
      }

    // Serial.print("placex");
    // Serial.println(placex);
    // Serial.print("placey");
    // Serial.println(placey);
    }
  }

  if (cluth == 1){
    Mouse.move(placex,placey,0);
  }

  if (leftbut == 0){
    if (!Mouse.isPressed(MOUSE_LEFT)){
      Mouse.press(MOUSE_LEFT);
    }
    
    
  }else{
    Mouse.release(MOUSE_LEFT);
  }


  if (rightbut == 0){
    if (!Mouse.isPressed(MOUSE_RIGHT)){
      Mouse.press(MOUSE_RIGHT);
    }
    
    
  }else{
    Mouse.release(MOUSE_RIGHT);
  }
  
  delay(10);
}