//
//  Demo code for FPC1020 Fingerprint Sensor
//  Created by Deray on 2015-10-07.
//

#include <SoftwareSerial.h>
#include <FPC1020.h>

#define reserButton 13
#define newIDbutton 12

extern unsigned char l_ucFPID;
extern unsigned char rBuf[192];  //Receive return data

#define sw_serial_rx_pin 2 //  Connect this pin to TX on the FPC1020
#define sw_serial_tx_pin 3 //  Connect this pin to RX on the FPC1020

SoftwareSerial swSerial(sw_serial_rx_pin, sw_serial_tx_pin); // Fingerprint serial (RX, TX)
FPC1020 Finger(&swSerial);

void setup(){
    Serial.begin(19200);
    pinMode(4, INPUT); // IRQ
    pinMode(reserButton,INPUT_PULLUP);
    pinMode(newIDbutton,INPUT_PULLUP);
    
    Serial.println("Fingerprint Test ! ");
}

void loop(){
    unsigned int User_ID = 0;
    unsigned char incomingNub;
    unsigned int  matchUserID = 0;
    unsigned char rtf = 0;
    
   
        
      
//------------------------enroll new------------------------------------------------------->        
          
if(digitalRead(newIDbutton) == LOW){ 
              delay(1000);
              
              Serial.println("Please input the new user ID (0 ~ 99).");
              while(Serial.available()<=0);
              delay(100);
              incomingNub = Serial.available();
              for(char i=incomingNub; i>=1; i--){
                  User_ID = User_ID + (Serial.read()-0x30)*pow(10,(i-1));
              }
              
              Serial.println("Add Fingerprint, please put your finger on the Fingerprint Sensor.");
              rtf = Finger.Enroll(User_ID);
              
              if(rtf == TRUE) { 
                  Serial.print("Success, your User ID is: "); 
                  Serial.println( User_ID , DEC);
              }
              else if (rtf == FALSE) {
                  Serial.println("Failed, please try again.");
              }
              else if( rtf == ACK_USER_OCCUPIED){
                  Serial.println("Failed, this User ID alread exsits.");
              }
              else if( rtf == ACK_USER_EXIST){
                  Serial.println("Failed, this fingerprint alread exsits.");
              }
}
              delay(3000);
//-------------------------------------------------------------------->
Serial.println("Match Fingerprint, please put your finger on the Sensor.");
       
             if( Finger.Search()){
             Serial.print("Success, your User ID is: "); 
             Serial.println( l_ucFPID, DEC);
             }
             
             else {
                 Serial.println("Failed, please try again.");
             }   


 if( (l_ucFPID ) == 67){Serial.println("medio");}
                           
             delay(1000);


  if(Finger.PrintUserID()){
                 Serial.print("Number of Fingerprint User is:"); 
                 unsigned char UserNumb;
                 UserNumb = (l_ucFPID-2)/3;
            
                 Serial.println(UserNumb,DEC);
                 Serial.println("Print all the User ID:"); 
                 
                 for(char i = 0; i < UserNumb; i++){
                     Serial.println(rBuf[12+i*3],DEC);
                 }
             }
             
             else {
                 Serial.println("Print User ID Fail!");
             }
//-------------------------DELETE ------------------------------------------------------------------------------>             
if(digitalRead(reserButton) == LOW){ delay(10); Finger.Clear(); Serial.println("Delete All Fingerprint User Success!");}

          
        }
