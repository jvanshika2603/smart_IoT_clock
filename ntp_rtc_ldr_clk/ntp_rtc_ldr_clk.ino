// ****************************************************************************************************
//
// Hardware Used:
// - Common Anode 7-Segment Display
// - ESP8266
// - TM1637 Display Module
// - DS3231 RTC Module
// - 10K Resistor
// - LDR (Light Dependent Resistor)
//
// Code Workflow:
//
// 1. Uses WiFiManager to eliminate the need for hardcoding SSID and password.
// 2. Attempts to connect to NTP server up to 10 times.
//    - If unsuccessful, skips RTC update and continues using the existing RTC time.
// 3. Upon successful NTP response:
//    - Compares RTC time (hours, minutes, seconds) with NTP time.
//    - Updates RTC only if there is a mismatch.
// 4. Continuously reads time from the RTC module and displays it on the 7-segment display.
// 5. Performs automatic NTP synchronization once daily at a predefined time.
// 6. Monitors analog input (A0) from LDR:
//    - Adjusts display brightness based on ambient light conditions.
//
// Author: Vanshika Jain
// Date: January, 2026
//
// *****************************************************************************************************



#include <TM1637Display.h> 
#include <NTPClient.h>     
#include <ESP8266WiFi.h>
#include <WiFiUdp.h>
#include <RTClib.h>
#include <WiFiManager.h>
#include <time.h>

// Set the UTC Time offset in seconds
const long utcOffsetInSeconds = 19800;  //+5:30 for IST

// Define NTP Client to get the time
WiFiUDP ntpUDP;

// Set up the Network Time Protocol Client, update with fresh time every 10 minutes
// NTPClient timeClient(ntpUDP, "85.21.78.23", utcOffsetInSeconds, 600000);     // Seems someone is running it's own NTP server  cello.corbina.net. Provided in one of the code

NTPClient timeClient(ntpUDP, "pool.ntp.org", utcOffsetInSeconds, 600000);

// Define the connections pins for TM1637 4 digit 7 segment display - I2C Bus
#define CLK D5
#define DIO D6

// Define the connections pin for DS3231 RTC Module - I2C Bus (Use default SCL & SDA pins of Node MCU)
// SCL - GPIO5 - D1
// SDA - GPIO4 - D2
// VCC - VCC
// GNG - GND

// LDR for auto-brightness adjustment
// 3.3V - 10K
// LDR - GND
// Common pin - A0


// ********** Create rtc and display object

RTC_DS3231 rtc;
TM1637Display display = TM1637Display(CLK, DIO);

bool res;
int A, B, C, E, F, G, i, k, ldrStatus;
int currentDay, currentMonth, currentYear;

int M = 0;
int N = 0;
int ldrPin = A0;

int SyncHr = 11;  // Set Hr, Min, Sec when NTP sync to be done everyday
int SyncMin = 0;
int SyncSec = 0;

int brt = 1;    // Low brightness
int BRT = 4;    // High brightness


void setup() {

  Serial.begin(115200);

  // Clear the display:
  display.clear();

  pinMode(ldrPin, INPUT);

  // Set the display brightness (0-7):
  display.setBrightness(BRT);

  // ********** Connect to the wifi point

  Serial.println("Connect Wifi");
  display.showNumberDecEx(1000);
  delay(2000);

  // Start Wifi manager web interface
  WiFiManager wm;
  //wm.resetSettings();
  wm.setConfigPortalTimeout(180);

  // bool res;
  res = wm.autoConnect("NTP Clock");
  if (!res) {
    Serial.println("Failed to connect Wifi");
    // ESP.restart();
  }
  else {
    //if you get here you have connected to the WiFi
    Serial.println("connected Wifi");
    display.showNumberDecEx(1111);
    delay(2000);
  }

  // ********** Check if RTC is connected correctly

  Serial.println("Check if RTC is connected correctly");
  display.showNumberDecEx(2000);
  delay(2000);

  // Check if RTC is connected correctly
  if (! rtc.begin()) {
    Serial.println("Couldn't find RTC");
    while (1);
  } else {
    Serial.println("RTC connected");
    display.showNumberDecEx(2222);
    delay(2000);
  }

  // ********** Start the time client

  Serial.println("Connect NTP");
  display.showNumberDecEx(3000);

  timeClient.begin();

  // ********** Update RTC for the first time

  Update_RTC();

}



void Update_RTC() {

  // ********** Start the time client

  A = 3000;

  Serial.println("Update NTP");
  display.showNumberDecEx(A);
  delay(2000);

  for (i = 1; i <= 10; i++) {

    A++;

    display.showNumberDecEx(A);

    res = timeClient.forceUpdate();
    if (!res) {
      Serial.println("Failed to connect NTP - " + String(i) + "");
      k = 0;
    }
    else {
      Serial.println("connected NTP - " + String(i) + "");
      display.showNumberDecEx(3333);
      delay(2000);
      k = 1;
      break;
    }
  }

  Serial.println("Value of K - " + String(k) + "");

  // ********** Start RTC status check & time sync only after successful NTP sync

  if (k == 1) {

    Serial.println("Check if the RTC time is not correct");
    display.showNumberDecEx(4000);
    delay(2000);

    A = timeClient.getHours();
    B = timeClient.getMinutes();
    C = timeClient.getSeconds();

    Serial.println("NTP Time - hh mm ss: " + String(A) + " " + String(B) + " " + String(C) + "");

    // NTPlib has no function to get Day, Month Year. So write a time struct to get these from epoch time
    // Get Day, Month, Year

    time_t epochTime = timeClient.getEpochTime();
    struct tm *ptm = gmtime ((time_t *)&epochTime);

    currentDay = ptm->tm_mday;
    currentMonth = ptm->tm_mon + 1;
    currentYear = ptm->tm_year + 1900;

    Serial.println("NTP Date - dd mm yy: " + String(currentDay) + " " + String(currentMonth) + " " + String(currentYear) + "");

    // ********** Check if the RTC time is incorrect

    DateTime now = rtc.now();
    E = now.hour();
    F = now.minute();
    G = now.second();

    // Set RTC the time:

    Serial.println("NTP Time : " + String(A) + " " + String(B) + " " + String(C) + "");
    Serial.println("RTC Time : " + String(E) + " " + String(F) + " " + String(G) + "");

    if (E != A || F != B || G != C) {
      rtc.adjust(DateTime(currentYear, currentMonth, currentDay, A, B, C));
      Serial.println("RTC time set - time was not correct");
      display.showNumberDecEx(4444);
      delay(2000);
    } else {
      Serial.println("Time OK");
      display.showNumberDecEx(4666);
      delay(2000);
    }
  } else {
    Serial.println("NTP connection failed");
    display.showNumberDecEx(0000, 0b00000000, true, 4, 0);
    delay(2000);
  }
}



void loop() {

  DateTime now = rtc.now();
  E = now.hour();
  F = now.minute();
  G = now.second();

  if (E == 0) {
    E = 12;
  }

  // ********** Display Time - HH:MM

  // Display the hours
  display.showNumberDecEx(E, 0b01000000, false, 2, 0);  // Disabled leading zero if hour is in single digit - make True if needed
  // Display the minutes
  display.showNumberDecEx(F, 0b01000000, true, 2, 2);  // 0b01000000 & 0b00000000 controls On & OFF of colon dots
  delay(500);

  // Display the hours
  display.showNumberDecEx(E, 0b00000000, false, 2, 0);
  // Display the minutes
  display.showNumberDecEx(F, 0b00000000, true, 2, 2);
  delay(500);

  // ********** Update RTC with NTP

  if (SyncHr == E & SyncMin == F & SyncSec == G) {

    Serial.println("");
    Serial.println("Start NTP update from loop");
    Serial.println("");

    Update_RTC();

    Serial.println("");
    Serial.println("End NTP update from loop");
    Serial.println("");
  }

  // ********** Set brightness based on ambient light conditions

  ldrStatus = analogRead(ldrPin);
  Serial.print("ldrStatus : ");
  Serial.println(ldrStatus);

  if (ldrStatus > 600 & brt != 1) {
    M++;
    Serial.print("M : ");
    Serial.println(M);

    if (M > 10 ) {
      brt = 1;
      display.setBrightness(brt);
      Serial.println("It's dark - reduced brightness to " + String(brt) + "");
      M = 0;
      N = 0;
    }
  }

  if (ldrStatus < 400 & brt == 1) {
    N++;
    Serial.print("N : ");
    Serial.println(N);

    if (N > 10 ) {
      brt = BRT;
      display.setBrightness(brt);
      Serial.println("It's bright - increased brightness to " + String(brt) + "");
      M = 0;
      N = 0;
    }
  }
}
