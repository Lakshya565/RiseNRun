#include <Servo.h>
#include <stdio.h>
#include <driverlib.h>

#include <Encoder.h>
#include <Romi_Motor_Power.h>
#include <RSLK_Pins.h>
#include <SimpleRSLK.h>

#define   LEFT_MOTOR   0
#define   RIGHT_MOTOR   1
#define   BOTH_MOTORS   2
#define   MOTOR_DIR_FORWARD   0
#define   MOTOR_DIR_BACKWARD   1

Servo xboy;

void setup() {
  Serial.begin(115200);
  randomSeed(analogRead(P4_3));
  xboy.attach(P2_5);//servo
  pinMode(P4_1, OUTPUT);//buzzer
  pinMode(P6_5, INPUT);//touch sensor
  pinMode(P4_7, INPUT_PULLUP);//red
  pinMode(P1_5, INPUT_PULLUP);//blue
  pinMode(P4_6, INPUT_PULLUP);//green
  pinMode(P6_1, INPUT);//pot
  pinMode(P6_0, INPUT);//joystick x
  pinMode(P4_4, INPUT);//joystick y
  Serial.println("TEST");
  setupRSLK();
  
}

void loop() {   
   Serial.println("Set timer(<20 seconds):"); 
   while (Serial.available()==0){
    
   }
   String timer = Serial.readString();
   Serial.println("Set RiseNRun Speed");
   while (Serial.available()==0){
    
   }
   String speed  = Serial.readString();
   for(int i = (timer.toInt()); i>=0; i--){//placeholder for timer
        Serial.println(i);
        delay(1000);
    }
    enableMotor(BOTH_MOTORS);
    setMotorDirection(BOTH_MOTORS, MOTOR_DIR_FORWARD);
    setMotorSpeed(BOTH_MOTORS, (speed.toInt()));
    
    while(digitalRead(P6_5) == 0){
        xboy.write(170);//skibidi hand which probably won't work bc of manual buzzer delays
        for(int i = 0; i<1000; i++){
          buzz();
        }
        xboy.write(10);
        for(int i = 0; i<1000; i++){
          buzz();
        }
    }
    
    disableMotor(BOTH_MOTORS);
  //once the touch sensor has been pressed
  //make a loop to do three times, generate random number, call task function
    for(int i = 1; i<=3; i++){
      int randomNumber = (int)(random(9));
      Serial.println(randomNumber);
      taskGenerator(randomNumber);
    }
  digitalWrite(P4_1, LOW);//turns off buzzer
}
void taskGenerator(int num){
  if(num == 0){
    //red button
    Serial.println("Press the red button");
    while(digitalRead(P4_7) == 1){
      buzz();
    }
    
  }
  if(num == 1){
    //blue button
    Serial.println("Press the blue button");
    while(digitalRead(P1_5) == 1){
      buzz();
    }

  }
  if(num == 2){
    //green button
    Serial.println("Press the green button");
    while(digitalRead(P4_6) == 1){
      buzz();
    }
  }
  if(num == 3){
    //potentiometer high
    Serial.println("Fully twist the dial right");
    while(analogRead(P6_1) <= 950){
      buzz();
    }
  }
  if(num == 4){
    //joystick up
    Serial.println("Tilt the joystick up");
    while(analogRead(P4_4) <= 800){
      buzz();
    }
  }
  if(num == 5){
    //joystick down
    Serial.println("Tilt the joystick down");
    while(analogRead(P4_4) >= 150){
      buzz();
    }
  }
  if(num == 6){
    //joystick left
    Serial.println("Tilt the joystick left");
    while(analogRead(P6_0) >= 200){
      buzz();
    }
  }
  if(num == 7){
    //joystick right
    Serial.println("Tilt the joystick right");
    while(analogRead(P6_0) <= 800){
      buzz();
    }
  }
  if(num == 8){
    //pot low
    Serial.println("Fully twist the dial left");
    while(analogRead(P6_1) >= 150){
      buzz();
    }
  }
  
}
void buzz(){
  digitalWrite(P4_1, HIGH);
  delayMicroseconds(250);
  digitalWrite(P4_1, LOW);
  delayMicroseconds(50);
}