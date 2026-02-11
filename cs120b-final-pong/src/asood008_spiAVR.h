#ifndef SPIAVR_H
#define SPIAVR_H
#include "asood008_helper.h"
#include "asood008_sprites.h"
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>


//B5 should always be SCK(spi clock) and B3 should always be MOSI. If you are using an
//SPI peripheral that sends data back to the arduino, you will need to use B4 as the MISO pin.
//The SS pin can be any digital pin on the arduino. Right before sending an 8 bit value with
//the SPI_SEND() funtion, you will need to set your SS pin to low. If you have multiple SPI
//devices, they will share the SCK, MOSI and MISO pins but should have different SS pins.
//To send a value to a specific device, set it's SS pin to low and all other SS pins to high.

// Outputs, pin definitions
#define PIN_SCK                   PORTB5//SHOULD ALWAYS BE B5 ON THE ARDUINO
#define PIN_MOSI                  PORTB3//SHOULD ALWAYS BE B3 ON THE ARDUINO
#define PIN_SS                    PORTB2

// commands
const char RAMWR = 0x2C, SWRESET = 0x01, CASET = 0x2A, RASET = 0x2B, MADCTL = 0x36;
const char COLMOD = 0x3A, DISPON = 0x29, SLPOUT = 0x11;


//If SS is on a different port, make sure to change the init to take that into account.
void SPI_INIT(){
    DDRB |= (1 << PIN_SCK) | (1 << PIN_MOSI) | (1 << PIN_SS);//initialize your pins. 
    SPCR |= (1 << SPE) | (1 << MSTR); //initialize SPI coomunication
}


void SPI_SEND(char data)
{
    SPDR = data;//set data that you want to transmit
    while (!(SPSR & (1 << SPIF)));// wait until done transmitting
}

void cs_low(){
  PORTB = SetBit(PORTB, 0, 0);
}

void cs_high(){
  PORTB = SetBit(PORTB, 0, 1);
}

void dc_low(){
  PORTB = SetBit(PORTB, 2, 0);
}

void dc_high(){
  PORTB = SetBit(PORTB, 2, 1);
}

void reset_low(){
  PORTB = SetBit(PORTB, 1, 0);
}

void reset_high(){
  PORTB = SetBit(PORTB, 1, 1);
}

void Send_Command(char command){
    dc_low();
    cs_low(); 
    SPI_SEND(command);
    cs_high();
}

void Send_Data(char data){
    dc_high();
    cs_low(); 
    SPI_SEND(data);
    cs_high(); 
}

void HardwareReset(){
  reset_low(); // set reset pin to low
  _delay_ms(200);
  reset_high(); // set reset pin to high
  _delay_ms(200);
}

void ST7735_init(){
  HardwareReset();
  Send_Command(SWRESET); //SWRESET
  _delay_ms(150);
  Send_Command(SLPOUT); //SLPOUT
  _delay_ms(200);
  Send_Command(COLMOD); //COLMOD
  Send_Data(0x05); //for 16 bit color mode. You can pick any color mode you want
  _delay_ms(10);
  Send_Command(DISPON); //DISPON
  _delay_ms(200);
}

void SetWindowColor(int x_1, int x_2, int y_1, int y_2, uint16_t color){
  Send_Command(CASET);
    Send_Data(0);
    Send_Data(x_1);
    Send_Data(0);
    Send_Data(x_2);
  Send_Command(RASET);
    Send_Data(0);
    Send_Data(y_1);
    Send_Data(0);
    Send_Data(y_2);


    // set block color
    Send_Command(RAMWR);
    
    int width = x_2 - x_1 + 1;
    int height = y_2 - y_1 + 1;

    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
          //Send_Data(0x00);
          Send_Data((color >> 8) & 0xFF);
          Send_Data(color & 0x00FF);       
        }
    }
}

void SetWindow(int x_1, int x_2, int y_1, int y_2){
  Send_Command(CASET);
    Send_Data(0);
    Send_Data(x_1);
    Send_Data(0);
    Send_Data(x_2);
  Send_Command(RASET);
    Send_Data(0);
    Send_Data(y_1);
    Send_Data(0);
    Send_Data(y_2);
}

void FillWindow(int x_1, int x_2, int y_1, int y_2, uint16_t color){
   // set block color
    Send_Command(RAMWR);
    
    int width = x_2 - x_1 + 1;
    int height = y_2 - y_1 + 1;

    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
          //Send_Data(0x00);
          Send_Data((color >> 8) & 0xFF);
          Send_Data(color & 0x00FF);       
        }
    }
}

void writeBitmapWelcome(int x_1, int x_2, int y_1, int y_2, const bool val[][32]){
  uint16_t color = 0x00;
  
  Send_Command(CASET);
    Send_Data(0);
    Send_Data(x_1);
    Send_Data(0);
    Send_Data(x_2);
  Send_Command(RASET);
    Send_Data(0);
    Send_Data(y_1);
    Send_Data(0);
    Send_Data(y_2);


    // set block color
    Send_Command(RAMWR);
    
    int width = x_2 - x_1 + 1;
    int height = y_2 - y_1 + 1;

    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            if(pgm_read_byte(&(val[i][j]))){
              color = 0x8c0a;
            }
            else{
              color = 0xFFFF;
            }

          //Send_Data(0x00);
          Send_Data((color >> 8) & 0xFF);
          Send_Data(color & 0x00FF);    

        }
        
    }
}




void writeBitmap(int x_1, int x_2, int y_1, int y_2, const bool val[][32], uint16_t color1, uint16_t color2){
  uint16_t color = 0x00;
  
  Send_Command(CASET);
    Send_Data(0);
    Send_Data(x_1);
    Send_Data(0);
    Send_Data(x_2);
  Send_Command(RASET);
    Send_Data(0);
    Send_Data(y_1);
    Send_Data(0);
    Send_Data(y_2);


    // set block color
    Send_Command(RAMWR);
    
    int width = x_2 - x_1 + 1;
    int height = y_2 - y_1 + 1;

    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            if(pgm_read_byte(&(val[i][j]))){
              color = color1; // background
            }
            else{
              color = color2; // foreground
            }

          //Send_Data(0x00);
          Send_Data((color >> 8) & 0xFF);
          Send_Data(color & 0x00FF);    

        }
        
    }
}
#endif /* SPIAVR_H */