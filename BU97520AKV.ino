/**********************************************************************/
/*This code is not clean and OFFCOURSE will be possible do it better! */ 
/*this is only a group of functions to be used as independent code,   */ 
/*and by this way will be possible to any person can do the changes   */ 
/*of code and see what happen.                                        */
/*The code don't depend of any external library or extenal functions  */
/*complicated.                                                        */
/*I'm let the values to sent as binnary, this allow swap bit by bit   */
/* to is possible test segment by segment without convert to HEX      */
/**********************************************************************/
/* This code show how is possible work with the driver:  */
/* BU97520AKV brand ROHM */
//
#define VFD_in 8  // Pin 78: SDI: Transfer data Also the Pin: 72 Output data 
#define VFD_clk 9 // Pin 77: SCL: Clock for serial data transfer. 
#define VFD_ce 10 // Pin 76: SCE: Chip enable 
#define VFD_inh 11 // When INHb = high (VDD), Display on 
#define addressWr 0x42 // address of BU97520AKV to send data is 0x42 addressWr! 
#define addressRd 0x43 // address of BU97520AKV to read keys is 0x43 addressRd! 
/*
//ATT: On the Uno and other ATMEGA based boards, unsigned ints (unsigned integers) are the same as ints in that they store a 2 byte value.
//Long variables are extended size variables for number storage, and store 32 bits (4 bytes), from -2,147,483,648 to 2,147,483,647.
*/
void setup() {
  pinMode(VFD_clk, OUTPUT);
  pinMode(VFD_in, OUTPUT);
  pinMode(VFD_ce, OUTPUT);
  pinMode(VFD_inh, OUTPUT);

  // for(uint8_t s = 0; s < 8; s++){
  //   digitalWrite(VFD_inh, HIGH); //activate the pin /INH of driver HIGH: ON, LOW: OFF
  //   delay(200);
  //   digitalWrite(VFD_inh, LOW);
  //   delay(200);
  // }
  digitalWrite(VFD_inh, HIGH); //activate the pin /INH of driver HIGH: ON, LOW: OFF

 //initialize the LED pin as an output:
  pinMode(13, OUTPUT);
  
  Serial.begin(115200); // only to debug  
  Serial.println("You reach a Reset Hardware!");               
}
void send_char(unsigned char a){
 unsigned char data = 170; //value to transmit, binary 10101010
 unsigned char mask = 1; //our bitmask
  data=a;
  digitalWrite(VFD_ce, LOW); // When strobe is low, all output is enable. If high, all output will be set to low.
  delayMicroseconds(5);
  digitalWrite(VFD_clk,LOW);// need invert the signal to allow 8 bits is is low only send 7 bits
  delayMicroseconds(5);
  for (mask = 0B00000001; mask > 0; mask <<= 1) { //iterate through bit mask
  digitalWrite(VFD_clk,LOW);// need invert the signal to allow 8 bits is is low only send 7 bits
  delayMicroseconds(5);
    if (data & mask){ // if bitwise AND resolves to true
      digitalWrite(VFD_in, HIGH);
      //Serial.print(1);
    }
    else{ //if bitwise and resolves to false
      digitalWrite(VFD_in, LOW);
      //Serial.print(0);
    }
    digitalWrite(VFD_clk,HIGH);// need invert the signal to allow 8 bits is is low only send 7 bits
    delayMicroseconds(5);
    //
    digitalWrite(VFD_ce, HIGH); // When strobe is low, all output is enable. If high, all output will be set to low.
  delayMicroseconds(5);
  }
}
void send_char_without(unsigned char a){
 unsigned char transmit = 15; //define our transmit pin
 unsigned char data = 170; //value to transmit, binary 10101010
 unsigned char mask = 1; //our bitmask
  data=a;
  for (mask = 0B00000001; mask > 0; mask <<= 1) { //iterate through bit mask
  digitalWrite(VFD_clk, LOW);
  delayMicroseconds(5);
    if (data & mask){ // if bitwise AND resolves to true
      digitalWrite(VFD_in, HIGH);
      //Serial.print(1);
    }
    else{ //if bitwise and resolves to false
      digitalWrite(VFD_in, LOW);
      //Serial.print(0);
    }
    digitalWrite(VFD_clk,HIGH);// need invert the signal to allow 8 bits is is low only send 7 bits
    delayMicroseconds(5);
  }
}
void sendAddressWithCE(unsigned char a){
 unsigned char data = 170; //value to transmit, binary 10101010
 unsigned char mask = 1; //our bitmask
 int i = -1;
  data=a;
  digitalWrite(VFD_ce, LOW); //
  delayMicroseconds(10);
  for (mask = 0B00000001; mask > 0; mask <<= 1) { //iterate through bit mask
   i++;
   digitalWrite(VFD_clk, LOW);
  delayMicroseconds(5);
    if (data & mask){ // if bitwise AND resolves to true
      digitalWrite(VFD_in, HIGH);
      //Serial.print(1);
    }
    else{ //if bitwise and resolves to false
      digitalWrite(VFD_in, LOW);
      //Serial.print(0);
    }
    digitalWrite(VFD_clk,HIGH);// 
    delayMicroseconds(1);
    if (i==7){
    //Serial.println(i);
    digitalWrite(VFD_ce, HIGH);
    delayMicroseconds(1);
    }  
  }
}
void send_char_4without(unsigned char a){
 unsigned char data = 170; //value to transmit, binary 10101010
 unsigned char mask = 1; //our bitmask
 int i = -1;
  data=a;
  for (mask = 0B00000001; mask <= 0B00001000; mask <<= 1) { //iterate through bit mask
   i++;
   digitalWrite(VFD_clk, LOW);
  delayMicroseconds(5);
    if (data & mask){ // if bitwise AND resolves to true
      digitalWrite(VFD_in, HIGH);
      //Serial.print(1);
    }
    else{ //if bitwise and resolves to false
      digitalWrite(VFD_in, LOW);
      //Serial.print(0);
    }
    digitalWrite(VFD_clk,HIGH);// 
    delayMicroseconds(1);
    if (i==3){
    // Serial.println(i, HEX);  //Only to debug, comment it normal mode!
    // Serial.println(mask, BIN); //Only to debug, comment it normal mode!
    //digitalWrite(VFD_ce, LOW);  //I can't is this here, because I use to send Bit on Blocks
    delayMicroseconds(1);
    }  
  }
}
// 
void allON(){
  //**********************START Block 00**************************
      sendAddressWithCE(addressWr); //(0x42) firts 8 bits is addressWr, every fixed as (0B010000011), see if clk finish LOW or HIGH Very important!
      //First Block 00 send 72 Bit (9*8=72)
      send_char_without(0B11111111);  send_char_without(0B11111111); //  7:0   -15:8 // 
      send_char_without(0B11111111);  send_char_without(0B11111111); // 23:16  -31:24//   
      send_char_without(0B11111111);  send_char_without(0B11111111); // 39:32  -47:40// 
      send_char_without(0B11111111);  send_char_without(0B11111111); // 55:48  -63:56
      send_char_without(0B11111111); // 71:64
      //
      delayMicroseconds(1);
      //The total of bit to send on this block is 72+22+2=96 Bit
      //          0 0 0 0 0 KM0 KM1 KM2            P0 P1 P2 FL DR DT FC0 FC1    //DT = 1/4 Duty drive (if = 0)           
      send_char_without(0B01000000);     send_char_without(0B00000011);           
      //    FC2 OC SC BU0 BU1 BU2 DD DD (DD word position: 0, 0) Length 24 bits 22+2
      send_char_without(0B00000000);  //send_char_without(0B00000100); //Bit "SC" with value "1" let all segments OFF
      digitalWrite(VFD_ce, LOW); //
  //**********************END Block 00*****************************
  //
  //*********************START Block 01****************************
      sendAddressWithCE(addressWr); // firts 8 bits is addressWr, every fixed as (0B010000011), see if clk finish LOW or HIGH Very important!
      //First Block 10 send 84 Bit (11*8-4=84)
      send_char_without(0B11111111);  send_char_without(0B11111111); // 79:72    87:80  
      send_char_without(0B11111111);  send_char_without(0B11111111); // 95:88   103:96
      send_char_without(0B11111111);  send_char_without(0B11111111); //111:104  119:112
      send_char_without(0B11111111);  send_char_without(0B11111111); //127:120  135:128
      send_char_without(0B11000000);  send_char_without(0B00000000); //143:136  151:144  //Bit 142~147 is dimmer to backlight, Bit 148~159 is Dimmer to LED's panel
      send_char_4without(0B1110);//155:152
      // 
      delayMicroseconds(1);
      //The total of bit to send on this block is 84+10+2=96 Bit
      //Adress + D73 ~ D156
      // PG1 PG2 PG3 PG4 PG5 PG6 PF0 PF1 PF2 PF3 DD DD (DD word position: 0, 1) Length 12 Bit 12+2

      send_char_without(0B00000000);  send_char_4without(0B0100);  
      digitalWrite(VFD_ce, LOW); //
  //**********************END Block 01*****************************
  //
  //*********************START Block 10****************************
      sendAddressWithCE(addressWr); // firts 8 bits is addressWr, every fixed as (0B010000011), see if clk finish LOW or HIGH Very important!
      //First Block 10 send 60 Bit (8*8-4=60)
      send_char_without(0B11111111);  send_char_without(0B11111111);  // 167:160  175:168 
      send_char_without(0B11111111);  send_char_without(0B11111111);  // 183:176  191:184
      send_char_without(0B11111111);  send_char_without(0B11111111);  // 199:192  207:200
      send_char_without(0B11111111);  send_char_4without(0B1111);     // 215:208  219:216
      //
      delayMicroseconds(1);
       //The total of bit to send on this block is 60+34+2=96 Bit
      //D157 ~ D216
      // 0 0 0 0 - 0 0 0 W10 W11 - W16 W17 W20 W21 - W26 W27 W30 W31 - W36 W37 DD DD (DD word position: 1, 0) Length 36 bits 34+2

      send_char_without(0B11111111);   send_char_without(0B11111111);   //  8:1   16:9
      send_char_without(0B11111111);   send_char_without(0B11111111);   // 24:17  32:25
      send_char_4without(0B1000); //Send only the last four bit and don't forget this contains the order of Block ID. 
      digitalWrite(VFD_ce, LOW); //
  //**********************END Block 10*****************************
  //
  //*********************START Block 11****************************
      digitalWrite(VFD_ce, LOW); //
      delayMicroseconds(10);
      sendAddressWithCE(addressWr); // firts 8 bits is addressWr, every fixed as (0B010000011), see if clk finish LOW or HIGH Very important!
      //First Block 11 send 60 Bit (8*8-4=60)
      send_char_without(0B11111111);  send_char_without(0B11111111); //  224:217  232:225
      send_char_without(0B11111111);  send_char_without(0B11111111); //  240:233  248:241
      send_char_without(0B11111111);  send_char_without(0B11111111); //  256:249  264:257
      send_char_without(0B11111111);  send_char_4without(0B1111);    //  272:265  275:273
      //
      delayMicroseconds(1);
      //The total of bit to send on this block is 60+34+2=96 Bit
      //D217 ~ D278
      // addressWr + bit. The total of control data is 94 bit + 2 DD
      // Note: the range of 3 groups is 8 in each block 10~17, 20~27, 30~37
      // 0 0 0 0 ~ 0 0 0 W40 W41 - W46 W47 - W50 W51 - W57 - W60 - W67 DD DD (DD word position: 1, 1) Length 36 bits 34+2

      send_char_without(0B00000000);   send_char_without(0B00000000); 
      send_char_without(0B00000000);   send_char_without(0B00000000); 
      send_char_4without(0B1100); //Send only the last four bit.
      digitalWrite(VFD_ce, LOW); //
  //**********************END Block 11*****************************
}
void allOFF(){
  //**********************START Block 00**************************
      sendAddressWithCE(addressWr); //(0x42) firts 8 bits is addressWr, every fixed as (0B010000011), see if clk finish LOW or HIGH Very important!
      //First Block 00 send 72 Bit (9*8=72)
      send_char_without(0B00000000);  send_char_without(0B00000000); //  7:0   -15:8 
      send_char_without(0B00000000);  send_char_without(0B00000000); // 23:16  -31:24
      send_char_without(0B00000000);  send_char_without(0B00000000); // 39:32  -47:40
      send_char_without(0B00000000);  send_char_without(0B00000000); // 55:48  -63:56
      send_char_without(0B00000000); // 71:64
      //
      delayMicroseconds(1);
      //The total of bit to send on this block is 72+22+2=96 Bit
      //          0 0 0 0 0 KM0 KM1 KM2            P0 P1 P2 FL DR DT FC0 FC1    //DT = 1/4 Duty drive (if = 0)           
      send_char_without(0B01000000);     send_char_without(0B00000011);           
      //    FC2 OC SC BU0 BU1 BU2 DD DD (DD word position: 0, 0) Length 24 bits 22+2
      send_char_without(0B00000000);  //send_char_without(0B00000100); //Bit "SC" with value "1" let all segments OFF
      digitalWrite(VFD_ce, LOW); //
  //**********************END Block 00*****************************
  //
  //*********************START Block 01****************************
      sendAddressWithCE(addressWr); // firts 8 bits is addressWr, every fixed as (0B010000011), see if clk finish LOW or HIGH Very important!
      //First Block 10 send 84 Bit (11*8-4=84)
      send_char_without(0B00000000);  send_char_without(0B00000000); // 79:72    87:80  
      send_char_without(0B00000000);  send_char_without(0B00000000); // 95:88   103:96
      send_char_without(0B00000000);  send_char_without(0B00000000); //111:104  119:112
      send_char_without(0B00000000);  send_char_without(0B00000000); //127:120  135:128
      send_char_without(0B11000000);  send_char_without(0B00000000); //143:136  151:144  //Bit 142~147 is dimmer to backlight, Bit 148~159 is Dimmer to LED's panel
      send_char_4without(0B1110);//155:152
      // 
      delayMicroseconds(1);
      //The total of bit to send on this block is 84+10+2=96 Bit
      //Adress + D73 ~ D156
      // PG1 PG2 PG3 PG4 PG5 PG6 PF0 PF1 PF2 PF3 DD DD (DD word position: 0, 1) Length 12 Bit 12+2

      send_char_without(0B00000000);  send_char_4without(0B0100);  
      digitalWrite(VFD_ce, LOW); //
  //**********************END Block 01*****************************
  //
  //*********************START Block 10****************************
      sendAddressWithCE(addressWr); // firts 8 bits is addressWr, every fixed as (0B010000011), see if clk finish LOW or HIGH Very important!
      //First Block 10 send 60 Bit (8*8-4=60)
      send_char_without(0B00000000);  send_char_without(0B00000000);  // 167:160  175:168 
      send_char_without(0B00000000);  send_char_without(0B00000000);  // 183:176  191:184
      send_char_without(0B00000000);  send_char_without(0B00000000);  // 199:192  207:200
      send_char_without(0B00000000);  send_char_4without(0B0000);     // 215:208  219:216
      //
      delayMicroseconds(1);
       //The total of bit to send on this block is 60+34+2=96 Bit
      //D157 ~ D216
      // 0 0 0 0 - 0 0 0 W10 W11 - W16 W17 W20 W21 - W26 W27 W30 W31 - W36 W37 DD DD (DD word position: 1, 0) Length 36 bits 34+2

      send_char_without(0B00000000);   send_char_without(0B00000000);   //  8:1   16:9
      send_char_without(0B00000000);   send_char_without(0B00000000);   // 24:17  32:25
      send_char_4without(0B1000); //Send only the last four bit and don't forget this contains the order of Block ID. 
      digitalWrite(VFD_ce, LOW); //
  //**********************END Block 10*****************************
  //
  //*********************START Block 11****************************
      digitalWrite(VFD_ce, LOW); //
      delayMicroseconds(10);
      sendAddressWithCE(addressWr); // firts 8 bits is addressWr, every fixed as (0B010000011), see if clk finish LOW or HIGH Very important!
      //First Block 11 send 60 Bit (8*8-4=60)
      send_char_without(0B00000000);  send_char_without(0B00000000); //  224:217  232:225
      send_char_without(0B00000000);  send_char_without(0B00000000); //  240:233  248:241
      send_char_without(0B00000000);  send_char_without(0B00000000); //  256:249  264:257
      send_char_without(0B00000000);  send_char_4without(0B0000);     // 272:265  275:273
      //
      delayMicroseconds(1);
      //The total of bit to send on this block is 60+34+2=96 Bit
      //D217 ~ D278
      // addressWr + bit. The total of control data is 94 bit + 2 DD
      // Note: the range of 3 groups is 8 in each block 10~17, 20~27, 30~37
      // 0 0 0 0 ~ 0 0 0 W40 W41 - W46 W47 - W50 W51 - W57 - W60 - W67 DD DD (DD word position: 1, 1) Length 36 bits 34+2

      send_char_without(0B00000000);   send_char_without(0B00000000); 
      send_char_without(0B00000000);   send_char_without(0B00000000); 
      send_char_4without(0B1100); //Send only the last four bit.
      digitalWrite(VFD_ce, LOW); //
  //**********************END Block 11*****************************
}
void msgHiFolks(){
  //**********************START Block 00**************************
      sendAddressWithCE(addressWr); //(0x42) firts 8 bits is addressWr, every fixed as (0B010000011), see if clk finish LOW or HIGH Very important!
      //First Block 00 send 72 Bit (9*8=72)
      send_char_without(0B00000000);  send_char_without(0B00000000); //  7:0   -15:8 
      send_char_without(0B00000000);  send_char_without(0B00000000); // 23:16  -31:24 
      send_char_without(0B00000000);  send_char_without(0B00000000); // 39:32  -47:40 
      send_char_without(0B00000000);  send_char_without(0B01110000); // 55:48  -63:56
      send_char_without(0B01000000); // 71:64
      //
      delayMicroseconds(1);
      //The total of bit to send on this block is 72+22+2=96 Bit
      //          0 0 0 0 0 KM0 KM1 KM2            P0 P1 P2 FL DR DT FC0 FC1    //DT = 1/4 Duty drive (if = 0)           
      send_char_without(0B01000000);     send_char_without(0B00000011);           
      //    FC2 OC SC BU0 BU1 BU2 DD DD (DD word position: 0, 0) Length 24 bits 22+2
      send_char_without(0B00000000);  //send_char_without(0B00000100); //Bit "SC" with value "1" let all segments OFF
      digitalWrite(VFD_ce, LOW); //
  //**********************END Block 00*****************************
  //
  //*********************START Block 01****************************
      sendAddressWithCE(addressWr); // firts 8 bits is addressWr, every fixed as (0B010000011), see if clk finish LOW or HIGH Very important!
      //First Block 10 send 84 Bit (11*8-4=84)
      send_char_without(0B00011010);  send_char_without(0B01011010); // 79:72    87:80 
      send_char_without(0B00001000);  send_char_without(0B00000000); // 95:88   103:96
      send_char_without(0B00000000);  send_char_without(0B00000000); //111:104  119:112
      send_char_without(0B00000000);  send_char_without(0B00000000); //127:120  135:128
      send_char_without(0B11000000);  send_char_without(0B00000000); //143:136  151:144  //Bit 142~147 is dimmer to backlight, Bit 148~155 is Dimmer to LED's panel
      send_char_4without(0B1110);//155:152
      // 
      delayMicroseconds(1);
      //The total of bit to send on this block is 84+10+2=96 Bit
      //Adress + D73 ~ D156
      // PG1 PG2 PG3 PG4 PG5 PG6 PF0 PF1 PF2 PF3 DD DD (DD word position: 0, 1) Length 12 Bit 12+2

      send_char_without(0B00000000);  send_char_4without(0B0100);  
      digitalWrite(VFD_ce, LOW); //
  //**********************END Block 01*****************************
  //
  //*********************START Block 10****************************
      sendAddressWithCE(addressWr); // firts 8 bits is addressWr, every fixed as (0B010000011), see if clk finish LOW or HIGH Very important!
      //First Block 10 send 60 Bit (8*8-4=60)
      send_char_without(0B00000101);  send_char_without(0B00000111);  // 167:160  175:168
      send_char_without(0B00000000);  send_char_without(0B00000000);  // 183:176  191:184
      send_char_without(0B00100101);  send_char_without(0B00100001);  // 199:192  207:200
      send_char_without(0B10010010);  send_char_4without(0B1000);     // 215:208  219:216
      //
      delayMicroseconds(1);
       //The total of bit to send on this block is 60+34+2=96 Bit
      //D157 ~ D216
      // 0 0 0 0 - 0 0 0 W10 W11 - W16 W17 W20 W21 - W26 W27 W30 W31 - W36 W37 DD DD (DD word position: 1, 0) Length 36 bits 34+2

      send_char_without(0B10011001);   send_char_without(0B00001000);   //  8:1   16:9
      send_char_without(0B00001110);   send_char_without(0B00000000);   // 24:17  32:25
      send_char_4without(0B1000); //Send only the last four bit and don't forget this contains the order of Block ID. 
      digitalWrite(VFD_ce, LOW); //
  //**********************END Block 10*****************************
  //
  //*********************START Block 11****************************
      digitalWrite(VFD_ce, LOW); //
      delayMicroseconds(10);
      sendAddressWithCE(addressWr); // firts 8 bits is addressWr, every fixed as (0B010000011), see if clk finish LOW or HIGH Very important!
      //First Block 11 send 60 Bit (8*8-4=60)
      send_char_without(0B00000000);  send_char_without(0B00000000); //  224:217  232:225  
      send_char_without(0B00000000);  send_char_without(0B00000000); //  240:233  248:241 
      send_char_without(0B00000000);  send_char_without(0B00000000); //  256:249  264:257
      send_char_without(0B00000000);  send_char_4without(0B1111);     // 272:265  275:273
      //
      delayMicroseconds(1);
      //The total of bit to send on this block is 60+34+2=96 Bit
      //D217 ~ D278
      // addressWr + bit. The total of control data is 94 bit + 2 DD
      // Note: the range of 3 groups is 8 in each block 10~17, 20~27, 30~37
      // 0 0 0 0 ~ 0 0 0 W40 W41 - W46 W47 - W50 W51 - W57 - W60 - W67 DD DD (DD word position: 1, 1) Length 36 bits 34+2

      send_char_without(0B00000000);   send_char_without(0B00000000); 
      send_char_without(0B00000000);   send_char_without(0B00000000); 
      send_char_4without(0B1100); //Send only the last four bit.
      digitalWrite(VFD_ce, LOW); //
  //**********************END Block 11*****************************
}
void dimmerExp(){
  for(uint8_t d = 0B00000001; d < 128; d = d << 1){
    Serial.println(d, BIN);
  //**********************START Block 00**************************
      sendAddressWithCE(addressWr); //(0x42) firts 8 bits is addressWr, every fixed as (0B010000011), see if clk finish LOW or HIGH Very important!
      //First Block 00 send 72 Bit (9*8=72)
      send_char_without(0B00000000);  send_char_without(0B00000000); //  7:0   -15:8 
      send_char_without(0B00000000);  send_char_without(0B00000000); // 23:16  -31:24 
      send_char_without(0B00000000);  send_char_without(0B00000000); // 39:32  -47:40 
      send_char_without(0B00000000);  send_char_without(0B01110000); // 55:48  -63:56
      send_char_without(0B01000000); // 71:64
      //
      delayMicroseconds(1);
      //The total of bit to send on this block is 72+22+2=96 Bit
      //          0 0 0 0 0 KM0 KM1 KM2            P0 P1 P2 FL DR DT FC0 FC1    //DT = 1/4 Duty drive (if = 0)           
      send_char_without(0B01000000);     send_char_without(0B00000011);           
      //    FC2 OC SC BU0 BU1 BU2 DD DD (DD word position: 0, 0) Length 24 bits 22+2
      send_char_without(0B00000000);  //send_char_without(0B00000100); //Bit "SC" with value "1" let all segments OFF
      digitalWrite(VFD_ce, LOW); //
  //**********************END Block 00*****************************
  //
  //*********************START Block 01****************************
      sendAddressWithCE(addressWr); // firts 8 bits is addressWr, every fixed as (0B010000011), see if clk finish LOW or HIGH Very important!
      //First Block 10 send 84 Bit (11*8-4=84)
      send_char_without(0B00011010);  send_char_without(0B01011010); // 79:72    87:80 
      send_char_without(0B00001000);  send_char_without(0B00000000); // 95:88   103:96
      send_char_without(0B00000000);  send_char_without(0B00000000); //111:104  119:112
      send_char_without(0B00000000);  send_char_without(0B00000000); //127:120  135:128
      send_char_without((0B00000000 | d) & 0xC0);  send_char_without((0B00000000 | d) & 0x6F); //143:136  151:144  //Bit 142~147 is dimmer to backlight, Bit 148~155 is Dimmer to LED's panel
      send_char_4without(0B1110);//155:152
      // 
      delayMicroseconds(1);
      //The total of bit to send on this block is 84+10+2=96 Bit
      //Adress + D73 ~ D156
      // PG1 PG2 PG3 PG4 PG5 PG6 PF0 PF1 PF2 PF3 DD DD (DD word position: 0, 1) Length 12 Bit 12+2

      send_char_without(0B00000000);  send_char_4without(0B0100);  
      digitalWrite(VFD_ce, LOW); //
  //**********************END Block 01*****************************
  //
  //*********************START Block 10****************************
      sendAddressWithCE(addressWr); // firts 8 bits is addressWr, every fixed as (0B010000011), see if clk finish LOW or HIGH Very important!
      //First Block 10 send 60 Bit (8*8-4=60)
      send_char_without(0B00000101);  send_char_without(0B00000111);  // 167:160  175:168
      send_char_without(0B00000000);  send_char_without(0B00000000);  // 183:176  191:184
      send_char_without(0B00100101);  send_char_without(0B00100001);  // 199:192  207:200
      send_char_without(0B10010010);  send_char_4without(0B1000);     // 215:208  219:216
      //
      delayMicroseconds(1);
       //The total of bit to send on this block is 60+34+2=96 Bit
      //D157 ~ D216
      // 0 0 0 0 - 0 0 0 W10 W11 - W16 W17 W20 W21 - W26 W27 W30 W31 - W36 W37 DD DD (DD word position: 1, 0) Length 36 bits 34+2

      send_char_without(0B10011001);   send_char_without(0B00001000);   //  8:1   16:9
      send_char_without(0B00001110);   send_char_without(0B00000000);   // 24:17  32:25
      send_char_4without(0B1000); //Send only the last four bit and don't forget this contains the order of Block ID. 
      digitalWrite(VFD_ce, LOW); //
  //**********************END Block 10*****************************
  //
  //*********************START Block 11****************************
      digitalWrite(VFD_ce, LOW); //
      delayMicroseconds(10);
      sendAddressWithCE(addressWr); // firts 8 bits is addressWr, every fixed as (0B010000011), see if clk finish LOW or HIGH Very important!
      //First Block 11 send 60 Bit (8*8-4=60)
      send_char_without(0B00000000);  send_char_without(0B00000000); //  224:217  232:225  
      send_char_without(0B00000000);  send_char_without(0B00000000); //  240:233  248:241 
      send_char_without(0B00000000);  send_char_without(0B00000000); //  256:249  264:257
      send_char_without(0B00000000);  send_char_4without(0B1111);     // 272:265  275:273
      //
      delayMicroseconds(1);
      //The total of bit to send on this block is 60+34+2=96 Bit
      //D217 ~ D278
      // addressWr + bit. The total of control data is 94 bit + 2 DD
      // Note: the range of 3 groups is 8 in each block 10~17, 20~27, 30~37
      // 0 0 0 0 ~ 0 0 0 W40 W41 - W46 W47 - W50 W51 - W57 - W60 - W67 DD DD (DD word position: 1, 1) Length 36 bits 34+2

      send_char_without(0B00000000);   send_char_without(0B00000000); 
      send_char_without(0B00000000);   send_char_without(0B00000000); 
      send_char_4without(0B1100); //Send only the last four bit.
      digitalWrite(VFD_ce, LOW); //
  //**********************END Block 11*****************************
  delay(500);
  }
}
void msgJVC(){
  //**********************START Block 00**************************
      sendAddressWithCE(addressWr); //(0x42) firts 8 bits is addressWr, every fixed as (0B010000011), see if clk finish LOW or HIGH Very important!
      //First Block 00 send 72 Bit (9*8=72)
      send_char_without(0B00000000);  send_char_without(0B00000000); //  7:0   -15:8 
      send_char_without(0B00000000);  send_char_without(0B00000000); // 23:16  -31:24 
      send_char_without(0B00000000);  send_char_without(0B00000000); // 39:32  -47:40 
      send_char_without(0B00000000);  send_char_without(0B01000000); // 55:48  -63:56
      send_char_without(0B00011000); // 71:64
      //
      delayMicroseconds(1);
      //The total of bit to send on this block is 72+22+2=96 Bit
      //          0 0 0 0 0 KM0 KM1 KM2            P0 P1 P2 FL DR DT FC0 FC1    //DT = 1/4 Duty drive (if = 0)           
      send_char_without(0B01000000);     send_char_without(0B00000011);           
      //    FC2 OC SC BU0 BU1 BU2 DD DD (DD word position: 0, 0) Length 24 bits 22+2
      send_char_without(0B00000000);  //send_char_without(0B00000100); //Bit "SC" with value "1" let all segments OFF
      digitalWrite(VFD_ce, LOW); //
  //**********************END Block 00*****************************
  //
  //*********************START Block 01****************************
      sendAddressWithCE(addressWr); // firts 8 bits is addressWr, every fixed as (0B010000011), see if clk finish LOW or HIGH Very important!
      //First Block 10 send 84 Bit (11*8-4=84)
      send_char_without(0B00000100);  send_char_without(0B10000101); // 79:72    87:80 
      send_char_without(0B01000001);  send_char_without(0B01011001); // 95:88   103:96
      send_char_without(0B00010010);  send_char_without(0B11111010); //111:104  119:112
      send_char_without(0B00011000);  send_char_without(0B00000110); //127:120  135:128
      send_char_without(0B11000000);  send_char_without(0B00000000); //143:136  151:144  //Bit 142~147 is dimmer to backlight, Bit 148~155 is Dimmer to LED's panel
      send_char_4without(0B1110);//155:152
      // 
      delayMicroseconds(1);
      //The total of bit to send on this block is 84+10+2=96 Bit
      //Adress + D73 ~ D156
      // PG1 PG2 PG3 PG4 PG5 PG6 PF0 PF1 PF2 PF3 DD DD (DD word position: 0, 1) Length 12 Bit 12+2

      send_char_without(0B00000000);  send_char_4without(0B0100);  
      digitalWrite(VFD_ce, LOW); //
  //**********************END Block 01*****************************
  //
  //*********************START Block 10****************************
      sendAddressWithCE(addressWr); // firts 8 bits is addressWr, every fixed as (0B010000011), see if clk finish LOW or HIGH Very important!
      //First Block 10 send 60 Bit (8*8-4=60)
      send_char_without(0B01001111);  send_char_without(0B00010000);  // 167:160  175:168
      send_char_without(0B00011010);  send_char_without(0B00000100);  // 183:176  191:184
      send_char_without(0B00000000);  send_char_without(0B00000000);  // 199:192  207:200
      send_char_without(0B11000010);  send_char_4without(0B0001);     // 215:208  219:216
      //
      delayMicroseconds(1);
       //The total of bit to send on this block is 60+34+2=96 Bit
      //D157 ~ D216
      // 0 0 0 0 - 0 0 0 W10 W11 - W16 W17 W20 W21 - W26 W27 W30 W31 - W36 W37 DD DD (DD word position: 1, 0) Length 36 bits 34+2

      send_char_without(0B00000100);   send_char_without(0B10001011);   //  8:1   16:9
      send_char_without(0B00000101);   send_char_without(0B00000000);   // 24:17  32:25
      send_char_4without(0B1000); //Send only the last four bit and don't forget this contains the order of Block ID. 
      digitalWrite(VFD_ce, LOW); //
  //**********************END Block 10*****************************
  //
  //*********************START Block 11****************************
      digitalWrite(VFD_ce, LOW); //
      delayMicroseconds(10);
      sendAddressWithCE(addressWr); // firts 8 bits is addressWr, every fixed as (0B010000011), see if clk finish LOW or HIGH Very important!
      //First Block 11 send 60 Bit (8*8-4=60)
      send_char_without(0B00000000);  send_char_without(0B00000000); //  224:217  232:225  
      send_char_without(0B00000000);  send_char_without(0B00000000); //  240:233  248:241 
      send_char_without(0B00000000);  send_char_without(0B00000000); //  256:249  264:257
      send_char_without(0B00000000);  send_char_4without(0B0000);     // 272:265  275:273
      //
      delayMicroseconds(1);
      //The total of bit to send on this block is 60+34+2=96 Bit
      //D217 ~ D278
      // addressWr + bit. The total of control data is 94 bit + 2 DD
      // Note: the range of 3 groups is 8 in each block 10~17, 20~27, 30~37
      // 0 0 0 0 ~ 0 0 0 W40 W41 - W46 W47 - W50 W51 - W57 - W60 - W67 DD DD (DD word position: 1, 1) Length 36 bits 34+2

      send_char_without(0B00000000);   send_char_without(0B00000000); 
      send_char_without(0B00000000);   send_char_without(0B00000000); 
      send_char_4without(0B1100); //Send only the last four bit.
      digitalWrite(VFD_ce, LOW); //
  //**********************END Block 11*****************************
}
void readButtons(){
    int inPin = 8;     // pushbutton connected to digital pin 7
    int val = 0;       // variable to store the read value
    int dataIn=0;

    byte array[32] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
    byte together = 0;

    unsigned char data = 0; //value to transmit, binary 10101010
    unsigned char mask = 1; //our bitmask

    array[0] = 1;

      digitalWrite(VFD_ce, LOW);
      delayMicroseconds(2);
      sendAddressWithCE(addressRd); // 
      //Now we change the direction to allow read on pin of Data!
      pinMode(8, INPUT_PULLUP);  // Important this point! Here I'm changing the direction of the pin to INPUT data.
      delayMicroseconds(2);
  //PORTD != B01010100; // this will set only the pins you want and leave the rest alone at
  //their current value (0 or 1), be careful setting an input pin though as you may turn 
  //on or off the pull up resistor  
  //This don't send the strobe signal, to be used in burst data send
                   for (int h =30; h > 0; h--) {
                      digitalWrite(VFD_clk, HIGH);  // Remember wich the read data happen when the clk go from LOW to HIGH! Reverse from write data to out.
                      delayMicroseconds(2);
                      val = digitalRead(inPin);
                           if (val){ // 
                            array[h] = 1;
                           }
                           else{ 
                           array[h] = 0;
                           }
                      digitalWrite(VFD_clk, LOW);
                      delayMicroseconds(2);
                   } 
                for (int bits = 30 ; bits > -1; bits--) {
                    Serial.print(array[bits]);
                } 
      Serial.println();
 digitalWrite(VFD_ce, LOW);
 delayMicroseconds(2);
 pinMode(8, OUTPUT);  // Important this point!  // Important this point! Here I'm changing the direction of the pin to OUTPUT data.
 delay(1);
}
void loop() {
  //dimmerExp();
  for(int i=0; i<4; i++){
      allON(); 
      delay(1500);
      readButtons();
      allOFF();
      delay(1500);
      readButtons();
  }    
  for(int i=0; i<4; i++){
      msgHiFolks();
      delay(1500);
      readButtons();
      allOFF();
      delay(1500);
      readButtons();
  }
  for(int i=0; i<4; i++){
      msgJVC();
      delay(1500);
      readButtons();
      allOFF();
      delay(1500);
    }                
}
