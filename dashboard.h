

#ifndef DASHBOARD_H
#define DASHBOARD_H

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <math.h>

void Test();
void clearDisplay();
void dashboard();
void input();
void drawClock(int hours, int minutes, int seconds, int centerX, int centerY);
void drawHourMarker(int angleDegrees, int centerX, int centerY);
void drawHand(int angleDegrees, int length, int centerX, int centerY, uint16_t color);
void drawDigitalClock(int hours, int minutes, int seconds);
void drawDayAndDate();


#endif