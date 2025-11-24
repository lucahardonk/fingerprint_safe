#include <SoftwareSerial.h>
#include <FPC1020.h>

extern unsigned char l_ucFPID;
extern unsigned char rBuf[192];  //Receive return data

#define sw_serial_rx_pin 4 //  Connect this pin to TX on the FPC1020
#define sw_serial_tx_pin 3 //  Connect this pin to RX on the FPC1020

#define voltageSensor A1
#define ledRosso 8
#define ledVerde 9
#define ledBlue 10
#define commonCatode 11
#define solenoid 5
//#define switchPorta 6


SoftwareSerial swSerial(sw_serial_rx_pin, sw_serial_tx_pin); // Fingerprint serial (RX, TX)
FPC1020 Finger(&swSerial);


void setup(){
    Serial.begin(19200);
    
    
    pinMode(ledRosso, OUTPUT); 
    pinMode(ledVerde, OUTPUT);
    pinMode(ledBlue, OUTPUT);
    pinMode(commonCatode, OUTPUT); 
    pinMode(solenoid, OUTPUT); 
    pinMode(voltageSensor, INPUT);
 //   pinMode(switchPorta, INPUT_PULLUP);
  
    
   Serial.println("Fingerprint Test ! ");
   digitalWrite(commonCatode,HIGH);
   digitalWrite(solenoid,LOW);  
}

void loop(){
    unsigned int User_ID = 0;
    unsigned char incomingNub;
    unsigned int  matchUserID = 0;
    unsigned char rtf = 0;


            
digitalWrite(solenoid,LOW);  

      
   if (analogRead(voltageSensor) >= 1000){ digitalWrite(commonCatode,LOW);digitalWrite(ledVerde,HIGH); digitalWrite(ledRosso,LOW);digitalWrite(ledBlue,LOW);} 
    else if (analogRead(voltageSensor) < 1000){digitalWrite(commonCatode,LOW);digitalWrite(ledVerde,LOW); digitalWrite(ledRosso,HIGH);digitalWrite(ledBlue,LOW);}
   delay(2000); 
   //  Serial.println(analogRead(A0));
   digitalWrite(commonCatode,LOW);digitalWrite(ledVerde,LOW); digitalWrite(ledRosso,LOW);digitalWrite(ledBlue,HIGH);

     
  

    
while(Serial.available()<=0){
           
       Serial.println("Match Fingerprint, please put your finger on the Sensor.");
       delay(1000); 
       
             if( Finger.Search()){
             Serial.print("Success, your User ID is: "); 
             Serial.println(l_ucFPID, DEC);
              
             
             if(l_ucFPID == 165){Serial.println("fai qui il tuo codice"); digitalWrite(solenoid,HIGH);delay(5000);} 
             if(l_ucFPID == 9){Serial.println("fai qui il tuo codice"); digitalWrite(solenoid,HIGH); delay(5000);}
             if(l_ucFPID == 252){Serial.println("fai qui il tuo codice"); digitalWrite(solenoid,HIGH);delay(5000); }
             if(l_ucFPID == 53){Serial.println("fai qui il tuo codice"); digitalWrite(solenoid,HIGH);delay(5000);}
             if(l_ucFPID == 124){Serial.println("fai qui il tuo codice"); digitalWrite(solenoid,HIGH);delay(5000);}
             if(l_ucFPID == 58){Serial.println("fai qui il tuo codice"); digitalWrite(solenoid,HIGH);delay(5000);} 
 }
                  else { Serial.println("Failed, please try again."); digitalWrite(solenoid,LOW);delay(5000);}
             
    break;}
            

 


    digitalWrite(solenoid,LOW);

    Serial.println("hey"); 
     





}
