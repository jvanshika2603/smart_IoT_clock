# 📟 ESP8266 NTP Clock with RTC & Auto Brightness

A smart digital clock built using ESP8266, DS3231 RTC, and TM1637 display.

## 🚀 Features
- WiFi setup using WiFiManager (no hardcoding)
- NTP time synchronization
- RTC backup (DS3231)
- Daily automatic sync
- Auto brightness using LDR
- Works offline after sync

## 🧰 Components
- ESP8266 (NodeMCU / ESP-12E)
- TM1637 7-segment display
- DS3231 RTC
- LDR + 10K resistor

## 🔌 Connections

### TM1637
CLK → D5  
DIO → D6  

### RTC (DS3231)
SDA → D2  
SCL → D1  

### LDR
3.3V → 10K → A0 → LDR → GND  

## ⚙️ Working
1. Connects WiFi using WiFiManager  
2. Fetches time from NTP  
3. Updates RTC if needed  
4. Displays time continuously  
5. Syncs once daily  
6. Adjusts brightness using LDR  

## 🕒 Time Settings
UTC Offset: 19800 (IST)

## 👩‍💻 Author
Vanshika Jain (2026)
