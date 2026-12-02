int dig1 = 8;
int dig2 = 9;
int dig3 = 2;

int MSD = 0;
int Middle = 0;
int LSD = 0;
int Position = 0;

const int buttonPin = A2; // Analog pin connected to the buttons
int buttonState = 0;      // Stores which button is pressed (0 = none)
const int inside = A1;
int insideState = 0;

int RequestedPosition = 0;
int floorReg = 0;
int liftposition = 0;
int GointTo = 0;

const int DoorDir = 4; // Direction
const int DoorPwm = 6; // Speed              
const int DoorOpenSensor = A3;     
const int DoorClosedSensor = A4;
const int LiftDir = 7; // Direction
const int LiftSpeed = 5; // Speed  


// Reads the button pin and works out which button is pressed
int readButton(int pin) {
  int sensorValue = analogRead(pin);  // Read the analog value from the button pin
  delay(100);                         // Optional delay to debounce the button
  if (buttonState == 0){
    if (sensorValue >= 170 && sensorValue < 300) {
      buttonState = 1;
    }
    if (sensorValue >= 300 && sensorValue < 600) {
     buttonState = 4;
    }
    if (sensorValue >= 600) {
      buttonState = 7;
  }

  

 // Test print: voltage read for the pressed button
 // Test print: button number
  return buttonState;
}
}

// Reads the three floor sensor pins and turns the binary into a decimal number
int floorPos(int x, int y, int z) {
  LSD = digitalRead(x);
  Middle = digitalRead(y);
  MSD = digitalRead(z);

  int floorReg = (LSD) + (Middle << 1) + (MSD << 2);
  return floorReg;
}

// Sets the outputs and the lift position (1, 2 or 3) from the floor reading
int setPosition(int floorReg) {
  if (floorReg == 1) {
    digitalWrite(14, LOW);
    digitalWrite(15, HIGH);
    Position = 1;
  }
  if (floorReg == 4) {
    digitalWrite(14, HIGH);
    digitalWrite(15, LOW);
    Position = 2;
  }
  if (floorReg == 7) {
    digitalWrite(14, HIGH);
    digitalWrite(15, HIGH);
    Position = 3;
  }
  return Position;
}

// Compares the requested floor with the lift position and prints what to do
int liftAction(int requested, int current) {
  if (requested == current) {
    Serial.println(" should stay here");
    Serial.println( current);
    Serial.println( requested);
    analogWrite(LiftSpeed,0);
    
   int value1 = analogRead(DoorClosedSensor);
   int value2 = analogRead(DoorOpenSensor);
 
    if (value2  > 800 && value2   < 900){ // if door is closed
    
      digitalWrite(DoorDir, HIGH);
      analogWrite(DoorPwm, 255);
    }
     if (value1  > 800 && value1  < 900)  { //if door is open
      analogWrite(DoorPwm, 0);
    }
    buttonState = 0;
    insideState =0;
return buttonState;
    
  }
}
  int liftAction2(int requested, int current) {
  if (requested == current) {
    Serial.println(" should stay here");
    Serial.println( current);
    Serial.println( requested);
    analogWrite(LiftSpeed,0);
    
   int value1 = analogRead(DoorClosedSensor);
   int value2 = analogRead(DoorOpenSensor);
 
    if (value2  > 800 && value2   < 900){ // if door is closed
    
      digitalWrite(DoorDir, HIGH);
      analogWrite(DoorPwm, 255);
    }
     if (value1  > 800 && value1  < 900)  { //if door is open
      analogWrite(DoorPwm, 0);
    }
    buttonState = 0;
    insideState =0;
return insideState;
  }

  
  else if (requested < current && requested > 0) {//Lift going down
    Serial.print("go down");
    Serial.println(current);
    Serial.println( requested);
    
    int value1 = analogRead(DoorClosedSensor);
  int value2 = analogRead(DoorOpenSensor);
  
  if (value1  > 800 && value1   < 900){ // if door is closed

    digitalWrite(DoorDir, HIGH);
    analogWrite(DoorPwm, 255);
   }
    if (value2  > 800 && value2  < 900)  { //if door is open
      analogWrite(DoorPwm, 0);
    }
    
  digitalWrite(LiftDir,HIGH);
  analogWrite (LiftSpeed,210);
  if (current == requested+1){
    analogWrite (LiftSpeed,160);
  }
  }
  else if (requested > current) {
    Serial.println("go up");
    Serial.println(current);
    Serial.println(requested);
    
   int value1 = analogRead(DoorClosedSensor);
   int value2 = analogRead(DoorOpenSensor);
  
  if (value1  > 800 && value1   < 900){ // if door is closed
    
    Serial.print("wants to open when closed");
    digitalWrite(DoorDir, LOW);
    analogWrite(DoorPwm, 255);
   }
    if (value2  > 800 && value2  < 900)  { //if door is open
      analogWrite(DoorPwm, 0);
    }
    digitalWrite(LiftDir,LOW);
    analogWrite (LiftSpeed,210);
  }
}

int insideButtons(int a){
        int insideValue = analogRead(a);
    //318 510 695
    if (insideState ==0){
      if (insideValue >= 300 && insideValue < 500) {
        insideState = 1;
      }
      if (insideValue >= 500 && insideValue < 600) {
        insideState = 4;
      }
      if (insideValue >= 600) {
        insideState = 7;
      }
    
      return insideState;
      
    }
}

void Passenger(int destination,int current){       // tells lift where to go after inside buttons pressed
  if (destination == current) {
    Serial.print(" open door");
    // stop motor completely
    //insert open door code
  }
  else if (destination < current && destination > 0) {
    Serial.print("go down");
    //insert close door code
    // MOTOR DOWN 
    //if current=destination-1
    //set motor speed to 1/2
  }
  else if (destination > current) {
    Serial.print("go up");
    //insert close door
    //motor up
    
  }
}

void calibrate(int floorReg){
  Serial.println("cal started");
 while (floorReg != 1){
digitalWrite(LiftDir,HIGH);
  analogWrite (LiftSpeed,180);
    floorReg = floorPos(dig1, dig2, dig3);
    Serial.println(floorReg);
  }
  
   analogWrite (LiftSpeed,0);
   Serial.println("cal finish");
}


void setup() {
  Serial.begin(9600);
  pinMode(dig1, INPUT_PULLUP);
  pinMode(dig2, INPUT_PULLUP);
  pinMode(dig3, INPUT_PULLUP);
  pinMode(14, OUTPUT);
  pinMode(15, OUTPUT);
  pinMode(LiftDir, OUTPUT);
pinMode(LiftSpeed, OUTPUT);
pinMode(DoorDir, OUTPUT);
pinMode(DoorPwm, OUTPUT);

   int floorReg = floorPos(dig1, dig2, dig3);
 calibrate(floorReg);
 int  RequestedPosition = readButton(buttonPin);
 int  liftposition = setPosition(floorReg);
 int GointTo = insideButtons(inside);
}

void loop(){
   RequestedPosition = readButton(buttonPin);
   floorReg = floorPos(dig1, dig2, dig3);
   liftposition = setPosition(floorReg);
  liftAction(RequestedPosition,floorReg);
   GointTo = insideButtons(inside);
  liftAction2(GointTo,floorReg);
  Serial.println(floorReg);  // Test print: floor reading as a decimal

}
 
