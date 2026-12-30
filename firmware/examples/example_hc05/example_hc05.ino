/*
   -- New project --

   This source code of graphical user interface
   has been generated automatically by RemoteXY editor.
   To compile this code using RemoteXY library 3.1.8 or later version
   download by link http://remotexy.com/en/library/
   To connect using RemoteXY mobile app by link http://remotexy.com/en/download/
     - for ANDROID 4.11.1 or later version;
     - for iOS 1.9.1 or later version;

   This source code is free software; you can redistribute it and/or
   modify it under the terms of the GNU Lesser General Public
   License as published by the Free Software Foundation; either
   version 2.1 of the License, or (at your option) any later version.
*/

//////////////////////////////////////////////
//        RemoteXY include library          //
//////////////////////////////////////////////

// RemoteXY select connection mode and include library
#define REMOTEXY_MODE__HARDSERIAL

#include <RemoteXY.h>

// RemoteXY connection settings
#define REMOTEXY_SERIAL Serial
#define REMOTEXY_SERIAL_SPEED 115200
#define REMOTEXY_ACCESS_PASSWORD "YOUR_PASSWORD"

// RemoteXY configurate
#pragma pack(push, 1)
uint8_t RemoteXY_CONF[] = // 51 bytes
    {255, 6, 0, 0, 0, 44, 0, 16, 27, 0, 5, 47, 60, 21, 30, 30, 2, 26, 31, 4,
     128, 7, 4, 89, 7, 2, 26, 4, 0, 5, 19, 5, 36, 2, 26, 4, 0, 13, 19, 5,
     36, 2, 26, 4, 176, 22, 14, 39, 5, 2, 26};

// this structure defines all the variables and events of your control interface
struct
{

  // input variables
  int8_t axes_x;    // from -100 to 100
  int8_t axes_y;    // from -100 to 100
  int8_t max_speed; // =0..100 slider position
  int8_t grip;      // =0..100 slider position
  int8_t pull;      // =0..100 slider position
  int8_t rotate;    // =-100..100 slider position

  // other variable
  uint8_t connect_flag; // =1 if wire connected, else =0

} RemoteXY;
#pragma pack(pop)

/////////////////////////////////////////////
//           END RemoteXY include          //
/////////////////////////////////////////////

#include <Servo.h>

#include "math.h"
#define PI 3.1415926535897932384626433832795

int ms1 = 0;
int ms2 = 0;
int max_input = 100;

float x = 1;
float y = 1;
float r = 0;
float phi = 0;
float temp;

Servo claw_grip; // d10
Servo claw_pull; // d9

int LMotorLpwm = 6;
int LMotorRpwm = 11;

int RMotorLpwm = 5;
int RMotorRpwm = 3;

// int A = 0;
// int B = 0;
// int ch1 = 0;
// int ch2 = 0;
// int ch3 = 0;
// int max_speed = 0;
// int speed_difference = 0;
int pull = 0;
int grip = 0;
bool led = 0;

void forward(int x, int y)
{
  if (x == 0)
  {
    analogWrite(LMotorLpwm, 0);
    analogWrite(LMotorRpwm, 0);
  }
  else if (x > 0 && x < 256)
  {
    analogWrite(LMotorLpwm, 0);
    analogWrite(LMotorRpwm, x);
  }
  else if (x < 0 && x > -256)
  {
    analogWrite(LMotorLpwm, -x);
    analogWrite(LMotorRpwm, 0);
  }

  if (y == 0)
  {
    analogWrite(RMotorRpwm, 0);
    analogWrite(RMotorLpwm, 0);
  }
  else if (y > 0 && y < 256)
  {
    analogWrite(RMotorRpwm, 0);
    analogWrite(RMotorLpwm, y);
  }
  else if (y < 0 && y > -256)
  {
    analogWrite(RMotorRpwm, -y);
    analogWrite(RMotorLpwm, 0);
  }
}

void setup()
{
  RemoteXY_Init();

  claw_pull.attach(9);
  claw_grip.attach(10);

  pinMode(LMotorLpwm, OUTPUT);
  pinMode(LMotorRpwm, OUTPUT);
  pinMode(RMotorLpwm, OUTPUT);
  pinMode(RMotorRpwm, OUTPUT);
  pinMode(13, OUTPUT);
}

void loop()
{
  RemoteXY_Handler();

  if (RemoteXY.connect_flag)
  {
    x = (float)RemoteXY.axes_x / max_input;
    y = (float)RemoteXY.axes_y / max_input;
    if (x == 0 && y == 0)
    {
      r = 0;
      phi = 0;
    }
    else
    {
      temp = x * sqrt(1 - y * y / 2);
      y = y * sqrt(1 - x * x / 2);
      x = temp;
      r = sqrt(x * x + y * y);
      if (x == 0 && 0 < y)
      {
        phi = PI / 2;
      }
      else if (x == 0 && y < 0)
      {
        phi = PI * 3 / 2;
      }
      else if (x < 0)
      {
        phi = atan(y / x) + PI;
      }
      else if (y < 0)
      {
        phi = atan(y / x) + 2 * PI;
      }
      else
      {
        phi = atan(y / x);
      }
    }
    ms1 = round(r * constrain(360 * sin(phi + PI / 4), -255, 255));
    ms2 = round(r * constrain(360 * sin(phi - PI / 4), -255, 255));

    forward(ms1, ms2);
    // speed_difference = 0;
    // max_speed = map(RemoteXY.max_speed, 0, 100, 0, 255);
    // ch1 = RemoteXY.axes_x;
    // ch2 = RemoteXY.axes_y;

    // ch3 = RemoteXY.rotate;

    pull = map(RemoteXY.pull, 0, 100, 0, 180);
    grip = map(RemoteXY.grip, 0, 100, 0, 180);

    // A = ch2;
    // B = A;

    // if (ch3 != 0)
    // {
    //   A = ch3;
    //   B = -ch3;
    // }
    // else
    // {

    //   if (ch1 > 0)
    //   {
    //     B = (B > 0) ? B - ch1 : B + ch1;
    //     if (A > 0 && B < 0)
    //       B = 0;
    //     else if (A < 0 && B > 0)
    //       B = 0;
    //     else if (A == 0)
    //       B = 0;
    //   }
    //   else if (ch1 < 0)
    //   {
    //     A = (A > 0) ? A + ch1 : A - ch1;
    //     if (B > 0 && A < 0)
    //       A = 0;
    //     else if (B < 0 && A > 0)
    //       A = 0;
    //     else if (B == 0)
    //       A = 0;
    //   }
    // }
    // A = (A * max_speed) / 100;
    // B = (B * max_speed) / 100;

    // if (speed_difference > 0)
    // {
    //   A = A - (A * speed_difference) / 255;
    // }
    // else
    // {
    //   B = B + (B * speed_difference) / 255;
    // }

    // A = constrain(A, -255, 255);
    // B = constrain(B, -255, 255);

    // forward(A, B);
  }
  else
  {
    forward(0, 0);
  }

  claw_pull.write(pull);
  claw_grip.write(grip);
  digitalWrite(13, led);
  led = !led;

  // use the RemoteXY structure for data transfer
  // do not call delay()
}