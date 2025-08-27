# XR872 DOOM Port

This project is a very simple DOOM Port for an "Alarmo" AI clone which uses the xradiotech XR872ats SoC

Example link:
https://aliexpress.com/item/1005009044218182.html

This DOOM Port uses many parts of this ESP32-C3 Code: https://github.com/Spritetm/esp32c3-doom-bauble

Youtube Demo and Teardown Video:

[https://www.youtube.com/watch?v=QutpZBTJRDY](https://www.youtube.com/watch?v=QutpZBTJRDY)

[![YoutubeVideo](https://img.youtube.com/vi/QutpZBTJRDY/0.jpg)](https://www.youtube.com/watch?v=QutpZBTJRDY)


The Code is messy and just copied together to make it work! Do not expect anything.

This base could very much be used to make some kind of Smart Home Display

![](offer_example.png)

## Compiling your own firmware

You can find the DOOM Source code under: [DOOM_SDK\project\example\doom_port](DOOM_SDK\project\example\doom_port)

Make sure to use: gcc-arm-none-eabi-4_9-2015q2 to compile or make the needed changes to get a newer GCC running

I needed to use Ubuntu 16.04 to get it to compile out of the box

## Flashing

The Included flashing tool is in Chinese only so simplest is to use a translator tool on your smartphone and make picture of it.

![](flashing_tool.png)

## Pinout

```
PB00 <- UART BL TX
PB01 <- UART BL RX
PA00
PA01
PA02
PA18/PA03 <- LCD CS
PB04 <- FLASH MOSI
PB07 <- FLASH CLK
PB03 <- LCD DC
PB05 <- FLASH MISO
PB02

PB06 <- FLASH CS
PB16
PB17

PA23
PA22
PA21 <- LCD CLK
PA20 <- Backlight VCC 1 = ON
PA19/PA17 <- LCD MOSI
PA07 <- Single Button Pullup LOW = Pressed
PA06
PA05
PA04 <- LCD Reset
PA11 <- Multi Button ADC
PA10 <- Backlight GN 1 = ON

PA09
PA08
PA16
PA15
PA14
```
