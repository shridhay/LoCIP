#include <BluetoothSerial.h>
#include <Adafruit_NeoPixel.h>
#define STEPPER_PIN_1 A0
#define STEPPER_PIN_2 A1
//#define STEPPER_PIN_3 A2
//#define STEPPER_PIN_4 A3
#define STEPPER_PIN_MAX 
BluetoothSerial SerialBT;
Adafruit_NeoPixel pixels(1, PIN_NEOPIXEL);
int step_number = 0;
byte BTData;

/* Check if Bluetooth configurations are enabled in the SDK */
#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error Bluetooth is not enabled! Please run `make menuconfig` to and enable it
#endif

void setup(){
  
  pixels.begin();
  pinMode(STEPPER_PIN_1, OUTPUT);
  pinMode(STEPPER_PIN_2, OUTPUT);
  Serial.begin(115200);
  SerialBT.begin();
  Serial.println("Bluetooth Started! Ready to pair...");
  
}

void loop(){

  Serial.print("Bootup Successful");
  
  if (SerialBT.available()){

    BTData = SerialBT.read();
    Serial.write(BTData);
    
  }

  if (SerialBT.connected()){
      
    pixels.setPixelColor(0, pixels.Color(0, 0, 255));
    pixels.show();
    
  }

  if (!SerialBT.connected()){
      
    pixels.setPixelColor(0, pixels.Color(255, 0, 0));
    pixels.show();
    
  }
  
  pixels.setPixelColor(0, pixels.Color(0, 255, 0));

  if (BTData == '8') {
    
   pixels.show();  
    
   for (int a = 0; a < 5; a++){
      
     OneStep(false);
     delay(2);   
      
   }
    
   pixels.clear();
   pixels.show();
    
  }

  if (BTData == '0') {
    
    pixels.show();  
    
    for (int a = 0; a < 10; a++){
      
      OneStep(false);
      delay(2);   
      
    }
    
    pixels.clear();
    pixels.show();
    
  }

  if(BTData == '1') {
    
    pixels.show();  
    
    for (int a = 0; a < 100; a++){
      
      OneStep(false);
      delay(2);   
      
    }
    
    pixels.clear();
    pixels.show();
    
  }
  
  if(BTData == '2') {
    
    pixels.show();  
    
    for (int a = 0; a < 1000; a++){
      
      OneStep(false);
      delay(2);   
      
    }
    
    pixels.clear();
    pixels.show();
    
  }

  if (BTData == '3') {
    
    pixels.show();  
    
    for (int a = 0; a < 5710; a++){
      
      OneStep(false);
      delay(2);   
      
    }
    
    pixels.clear();
    pixels.show();
    
  }

  if(BTData == '4') {
    
    pixels.show();
    
    for (int a = 0; a < 5710; a++){
      
      OneStep(true);
      delay(2);   
      
    }
    
    pixels.clear();
    pixels.show();
    
  }
 
}

void OneStep(bool dir){
    
  if(dir){
    
    switch(step_number){
      
      case 0:
        digitalWrite(STEPPER_PIN_1, HIGH);
        digitalWrite(STEPPER_PIN_2, LOW);
      //  digitalWrite(STEPPER_PIN_3, LOW);
      //  digitalWrite(STEPPER_PIN_4, LOW);
        break;
    
      case 1:
        digitalWrite(STEPPER_PIN_1, LOW);
        digitalWrite(STEPPER_PIN_2, HIGH);
      //  digitalWrite(STEPPER_PIN_3, LOW);
      //  digitalWrite(STEPPER_PIN_4, LOW);
        break;
        
      case 2:
        digitalWrite(STEPPER_PIN_1, LOW);
        digitalWrite(STEPPER_PIN_2, LOW);
      //  digitalWrite(STEPPER_PIN_3, HIGH);
      //  digitalWrite(STEPPER_PIN_4, LOW);
        break;
        
      case 3:
        digitalWrite(STEPPER_PIN_1, LOW);
        digitalWrite(STEPPER_PIN_2, LOW);
      //  digitalWrite(STEPPER_PIN_3, LOW);
      //  digitalWrite(STEPPER_PIN_4, HIGH);
        break;
        
} 

  }else{
    switch(step_number){
  case 0:
  digitalWrite(STEPPER_PIN_1, LOW);
  digitalWrite(STEPPER_PIN_2, LOW);
//  digitalWrite(STEPPER_PIN_3, LOW);
//  digitalWrite(STEPPER_PIN_4, HIGH);
  break;
  case 1:
  digitalWrite(STEPPER_PIN_1, LOW);
  digitalWrite(STEPPER_PIN_2, LOW);
//  digitalWrite(STEPPER_PIN_3, HIGH);
//  digitalWrite(STEPPER_PIN_4, LOW);
  break;
  case 2:
  digitalWrite(STEPPER_PIN_1, LOW);
  digitalWrite(STEPPER_PIN_2, HIGH);
//  digitalWrite(STEPPER_PIN_3, LOW);
//  digitalWrite(STEPPER_PIN_4, LOW);
  break;
  case 3:
  digitalWrite(STEPPER_PIN_1, HIGH);
  digitalWrite(STEPPER_PIN_2, LOW);
//  digitalWrite(STEPPER_PIN_3, LOW);
//  digitalWrite(STEPPER_PIN_4, LOW);
 
  
} 
  }
step_number++;
  if(step_number > 3){
    step_number = 0;
  }
}
