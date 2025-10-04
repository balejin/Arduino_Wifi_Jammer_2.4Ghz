# Overview
The project will be the construction of a Wi-Fi jammer using an Arduino chipset, Wi-Fi transceiver, and a mini OLED screen to display channel, and perform jamming on selected channels. The scanner will only perform within the 2.4Ghz band along all 14 channels.


# Purpose
The development of the jammer is for educational purposes only and will not be held accountable to legal action. It will be used to display the potential harm it has on Wi-Fi communications.

# Hardware and Tools
- Arduino Nano as the microcontroller
- NRF24L01 + PA + LNA 2.4g Wireless Transceiver
- 1.3 inch OLED LCD LED Display 7 pin (We preferably want a 4 pin)
- Any router that can transmit on the 2.4ghz band
- Arduino IDE

# Schematic
| Arduino Pin | nRF24 |
|-------------|-------|
| 9           | CE    |
| 13          | SCK   |
| 12          | MISO  |
| 10          | CNS   |
| 11          | MOSI  |
| 3V3         | VCC   |
| GND         | GND   |

| Arduino Pin | OLED 1.3 |
|-------------|----------|
| 13          | SCK      |
| 11          | SDA      |
| Vin         | VCC      |
| GND         | GND      |
| 5           | DC       |
| 6           | RES      |
| 7           | CS       |

| Arduino Pin | Button |
|-------------|--------|
| 2           | -      |
| 3           | -      |
