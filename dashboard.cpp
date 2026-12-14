#include "dashboard.h"
// OLED display size
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

// Initialize the OLED display with SSD1306_SWITCHCAPVCC for powering the display
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, SSD1306_SWITCHCAPVCC, 0x3C);

// Clock center and radius
#define CLOCK_RADIUS 20
#define ANALOG_CLOCK_X 32
#define ANALOG_CLOCK_Y 22  // Adjusted Y coordinate to move it higher
#define DIGITAL_CLOCK_X 75  // Adjusted X position for digital clock
#define DIGITAL_CLOCK_Y 16
#define DATE_Y_POSITION DIGITAL_CLOCK_Y + 24 // Increased value to lower the day and date

// Variables for time
unsigned long previousMillis = 0;
unsigned long currentMillis = 0;
const unsigned long interval = 1000; // 1 second interval

int seconds = 0;
int minutes = 40;
int hours = 8; // Start at 08:40:00


void mirrorAdafruitDisplay() {
  uint8_t* buffer = display.getBuffer(); // Get the display buffer
  int width = display.width();
  int height = display.height() / 8; // Height in pages (8 rows per page)

  // Iterate through each page (row group of 8 pixels)
  for (int page = 0; page < height; page++) {
    for (int col = 0; col < width / 2; col++) {
      // Calculate the mirrored column
      int mirroredCol = width - 1 - col;

      // Swap pixels between left and right columns
      uint8_t temp = buffer[page * width + col];
      buffer[page * width + col] = buffer[page * width + mirroredCol];
      buffer[page * width + mirroredCol] = temp;
    }
  }
}

void input() {
  // Initialize serial communication (optional for debugging)
  Serial1.begin(9600);

  // Initialize the OLED display
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial1.println(F("SSD1306 allocation failed"));
    for (;;); // Stop if OLED initialization fails
  }

  // Clear the display
  display.clearDisplay();
  
  // Draw a white outline around the entire screen
  display.drawRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, SSD1306_WHITE);
  
  // Display waiting message on OLED and Serial Monitor
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(20, 30);
  display.print("Waiting for input...");
  mirrorAdafruitDisplay();  // Mirror the display before updating
  display.display();
  Serial.println("Waiting for input...");
  
  // Wait for time input via Serial
  while (!Serial1.available()) {
    delay(100);  // Wait for input
  }

  // Read time input from Serial
  String inputTime = Serial1.readStringUntil('\n');
  inputTime.trim(); // Remove any extra spaces or newline characters
  
  // Parse the input time in HH:MM:SS format
  if (sscanf(inputTime.c_str(), "%d:%d:%d", &hours, &minutes, &seconds) == 3) {
    Serial.print("Time set to: ");
    Serial.println(inputTime);
  } else {
    Serial.println("Invalid time format, using default (08:40:00).");
    hours = 8; // Default time if input is invalid
    minutes = 40;
    seconds = 0;
  }
}


void drawCl() {
  

  // Get current time in milliseconds
  currentMillis = millis();

  // Update time every second
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;

    // Increment seconds
    seconds++;
    if (seconds >= 60) {
      seconds = 0;
      minutes++;
      if (minutes >= 60) {
        minutes = 0;
        hours++;
        if (hours > 23) {
          hours = 0; // Reset hours after 23
        }
      }
    }
  }
  display.clearDisplay();

  // Redraw the white outline around the screen
  display.drawRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, SSD1306_WHITE);

  // Draw the analog clock on the left
  drawClock(hours, minutes, seconds, ANALOG_CLOCK_X, ANALOG_CLOCK_Y);

  // Draw the digital clock on the right
  drawDigitalClock(hours, minutes, seconds);

  // Draw day and date below the digital clock
  drawDayAndDate();

  mirrorAdafruitDisplay();  // Mirror the display before updating
  // Update the display
  display.display();
}

void dashboard() {
  input();
  while(true){
    while(Serial1.available()==0){
      drawCl();
    }
    String input=Serial1.readString();
    if(input=="exit"){
      break;
    }
  }
}

// Clear the display
void clearDisplay(){
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();  // Clear the display buffer
  mirrorAdafruitDisplay();  // Mirror the display before updating
  display.display();
}

void drawClock(int hours, int minutes, int seconds, int centerX, int centerY) {
  // Draw the clock circle
  display.drawCircle(centerX, centerY, CLOCK_RADIUS, SSD1306_WHITE);

  // Draw clock hands
  drawHand(seconds * 6, CLOCK_RADIUS - 2, centerX, centerY, SSD1306_WHITE);          // Second hand
  drawHand(minutes * 6, CLOCK_RADIUS - 4, centerX, centerY, SSD1306_WHITE);          // Minute hand
  drawHand((hours % 12) * 30 + minutes / 2, CLOCK_RADIUS - 8, centerX, centerY, SSD1306_WHITE); // Hour hand

  // Draw the hour markers (12, 3, 6, 9)
  drawHourMarker(0, centerX, centerY);  // 12 o'clock
  drawHourMarker(90, centerX, centerY); // 3 o'clock
  drawHourMarker(180, centerX, centerY); // 6 o'clock
  drawHourMarker(270, centerX, centerY); // 9 o'clock
}

void drawHourMarker(int angleDegrees, int centerX, int centerY) {
  // Place small markers at specific angles (12, 3, 6, 9)
  float angle = angleDegrees * M_PI / 180.0;
  int markerLength = 4; // Length of the small pin
  int x1 = centerX + (CLOCK_RADIUS - markerLength) * sin(angle);
  int y1 = centerY - (CLOCK_RADIUS - markerLength) * cos(angle); // Inverted Y-axis for OLED
  int x2 = centerX + CLOCK_RADIUS * sin(angle);
  int y2 = centerY - CLOCK_RADIUS * cos(angle);

  display.drawLine(x1, y1, x2, y2, SSD1306_WHITE); // Draw the small pin (marker)
}

void drawHand(int angleDegrees, int length, int centerX, int centerY, uint16_t color) {
  float angle = angleDegrees * M_PI / 180.0;
  int x2 = centerX + length * sin(angle);
  int y2 = centerY - length * cos(angle); // Inverted Y-axis for OLED
  display.drawLine(centerX, centerY, x2, y2, color);
}

void drawDigitalClock(int hours, int minutes, int seconds) {
  // Convert hours, minutes, and seconds to a digital time format
  char timeStr[9];
  sprintf(timeStr, "%02d:%02d:%02d", hours, minutes, seconds);

  // Set a smaller digital time to prevent wrapping
  display.setTextSize(1);  // Make the digital clock a bit smaller
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(DIGITAL_CLOCK_X, DIGITAL_CLOCK_Y);
  display.print(timeStr);
}

void drawDayAndDate() {
  // Day and date text
  const char* day = "MONDAY";
  const char* date = "14TH FEB, 2025";

  // Display day (center-aligned relative to digital time and date)
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(DIGITAL_CLOCK_X + 3, DATE_Y_POSITION); // Adjusted to move the day towards the right

  display.print(day);

  // Display date (moved further to the left)
  display.setCursor(DIGITAL_CLOCK_X - 36, DATE_Y_POSITION + 8); // Moved further left
  display.print(date);
}

void mirrorAdafruitDisplay4() {
  uint8_t* buffer = display.getBuffer(); // Get the display buffer
  int width = display.width();
  int height = display.height() / 8; // Height in pages (8 rows per page)

  // Iterate through each page (row group of 8 pixels)
  for (int page = 0; page < height; page++) {
    for (int col = 0; col < width / 2; col++) {
      // Calculate the mirrored column
      int mirroredCol = width - 1 - col;

      // Swap pixels between left and right columns
      uint8_t temp = buffer[page * width + col];
      buffer[page * width + col] = buffer[page * width + mirroredCol];
      buffer[page * width + mirroredCol] = temp;
    }
  }
}

void showCenteredText(const char *text) {
  // Clear the display
  display.clearDisplay();

  // Measure text width and height
  int16_t x, y;
  uint16_t textWidth, textHeight;
  display.getTextBounds(text, 0, 0, &x, &y, &textWidth, &textHeight);

  // Calculate positions to center the text
  int16_t xPos = (SCREEN_WIDTH - textWidth) / 2;
  int16_t yPos = (SCREEN_HEIGHT - textHeight) / 2;

  // Set the cursor to the calculated position
  display.setCursor(xPos, yPos);

  // Print the text
  display.print(text);
  mirrorAdafruitDisplay4();
  // Display the text on the OLED
  display.display();
}





void Test() {
  // Initialize the OLED display
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;); // Stop if OLED initialization fails
  }
  // Clear the display
  display.clearDisplay();
  display.display();

  // Set large font size
  display.setTextSize(2); // Large font
  display.setTextColor(SSD1306_WHITE);

  // Display "Ready"
  showCenteredText("Ready");
  delay(4000); // Wait for 4 seconds

  

  // Record the time when "Set..." is displayed
  

  // Wait for Serial input
  while (Serial1.available() == 0) {}

  String input = Serial1.readString();
  input.trim(); // Remove any leading/trailing whitespace

  if (input.equalsIgnoreCase("go")) {
    delay(2000); // Simulate some delay before showing "Set..."

    // Display "Set..." after 2 seconds
    showCenteredText("Set...");
    

    // Generate random number and delay
    int randomNumber = random(4000, 10001);
    delay(randomNumber);

    // Display "Go..."
    showCenteredText("Go...");
    unsigned long startTime = millis();

    // Record the time after the "Go..." is displayed
    

    // Calculate elapsed time between showing "Set..." and the last "Go..."
    

    // Wait for the second "go"
    while (Serial1.available() == 0) {}
    input = Serial1.readStringUntil('\n');
  input.trim(); // Remove any leading/trailing whitespace

  if (input.equalsIgnoreCase("go")) {

     // Remove any leading/trailing whitespace

    
      unsigned long endTime = millis();
      unsigned long elapsedTime = endTime - startTime;
    display.clearDisplay();
    display.setCursor(0, 0);
    display.setTextSize(1);

    // Display the elapsed time in the Serial Monitor
    display.println("Time: ");
    display.print(elapsedTime-1000);
    display.println(" ms");
    mirrorAdafruitDisplay4();
    display.display();
    while(Serial1.available()==0){}
    }
      // Additional logic if necessary after second "go"
    
  }
}
