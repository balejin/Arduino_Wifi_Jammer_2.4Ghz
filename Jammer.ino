#include <SPI.h>
#include <Wire.h>
#include <RF24.h>
#include <nRF24L01.h>
#include <U8g2lib.h>

#define BT1 2
#define BT2 3
#define CE 8
#define CNS 9

U8G2_SSD1305_128X64_ADAFRUIT_1_4W_HW_SPI u8g2(U8G2_R0, 7, 5, 6); //dc 5 res 6 cs 7
RF24 radio(CE, CNS); // CE, CSN

bool jamming = false;
int channels = 0;
char buffer[32];

// Function to send noise, channel 14 transmits on a different frequency.
void jammer() {
    const char text[] = "xxxxxxxxxxxxxxxx"; // send the noise
       for (int i = ((channels * 5) + 1); i < ((channels * 5) + 23); i++) {
        radio.setChannel(i);
        radio.write(&text, sizeof(text));
       }
}

// Button to declare if it's jamming or not
void pressBt1() {
    jamming = !jamming;
    delay(200);
}

// Increments channels
void pressBt2() {
  static unsigned long last_interrupt_time = 0;
  unsigned long interrupt_time = millis();
  if (interrupt_time - last_interrupt_time > 200) {
    if (channels < 13) {
      channels++;
    } else {
      channels = 0;
    }
  }
  last_interrupt_time = interrupt_time;
}


void setup() {
    Serial.begin(57600);
    
    u8g2.begin();
    
    // Setup radio
    radio.begin();
    radio.startListening();
    radio.stopListening();

    pinMode(BT1, INPUT_PULLUP);
    pinMode(BT2, INPUT_PULLUP);
    pinMode(CE, OUTPUT);
    attachInterrupt(digitalPinToInterrupt(BT1), pressBt1, FALLING);
    attachInterrupt(digitalPinToInterrupt(BT2), pressBt2, FALLING);
    
    Serial.println("Jamming system ready...");
}

void loop() {
      u8g2.clearBuffer();
      u8g2.setFontMode(1);
      u8g2.setBitmapMode(1);
      u8g2.setFont(u8g2_font_4x6_tr);
      sprintf(buffer, "Channel: %d", channels + 1);
      u8g2.drawStr(2, 7, buffer);
      u8g2.sendBuffer();
      
    if (jamming) {
      u8g2.clearBuffer();
      u8g2.setFontMode(1);
      u8g2.setBitmapMode(1);
      u8g2.setFont(u8g2_font_4x6_tr);
      sprintf(buffer, "JAMMING CHANNEL: %d", channels + 1);
      u8g2.drawStr(27, 7, buffer);
      u8g2.sendBuffer();
      radio.setPALevel(RF24_PA_HIGH);
      radio.setDataRate(RF24_2MBPS);
    }
    while (jamming) {
        jammer(); // Continuously jam while jamming is true
    }
}
