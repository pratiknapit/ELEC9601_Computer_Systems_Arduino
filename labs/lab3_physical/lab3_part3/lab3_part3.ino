// C++ code
//

#include <Servo.h>

Servo servoLeft;
Servo servoRight;

const int irLedPinMid=6, irReceiverPinMid=7;   // Select these to match the IR LED/receiver pair that you are using
const int redLedPinMid = A1;                    // Select this to match the red LED next to the IR receiver you are using

const int irLedPinLeft=10, irReceiverPinLeft=11;   // Select these to match the IR LED/receiver pair that you are using
const int redLedPinLeft = A2;  

const int irLedPinRight=2, irReceiverPinRight=3;   // Select these to match the IR LED/receiver pair that you are using
const int redLedPinRight = A0;  


void forward();
void stop();
void right();
void left();
void full_turn();

// ------------------------------------------------------------
// array of function pointers - 
// truth table for functions for wall-hugging algorithm (always turn right, if not then forward, if not then left)
void (*actions[8])() {
    stop(), // index 0 = 000
    right(), // index 1 = 001
    forward(), //index 2 = 010
    right(), // index 3 = 011
    left(), // index 4 = 100
    right(), // index 5 = 101
    forward(), // index 6 = 110
    full_turn() //index 7 = 111
}

/*
PWM Values for Servo Motor speed and direction.
1300 = fast clockwise
1400 = slow clockwise
1500 = stop
1600 = slow anticlockwise
1700 = fast anticlockwise
*/

void setup()
{
  Serial.begin(9600);
  servoLeft.attach(13); 
  servoRight.attach(12);
  
  // SET calibration of Hz to detect from <5cm away in radius. 
  int mid_Hz = 40800;
  int left_Hz = 41500;
  int right_Hz = 41500; 

  // SET calibration of PWM for Left and Right servo motor to go straight.
  int left_servo_PWM_forward = 1550; //anti
  int right_servo_PWM_forward = 1475; //clock

  // SET calibration of PWM for Left and Right servo motor to go left 90 degrees.
  int left_servo_PWM_turn_left = 1400; //clockwise
  int right_servo_PWM_turn_left = 1400; //clockwise

  // SET calibration of PWM for Left and Right servo motor to go right 90 degrees.
  int left_servo_PWM_turn_left = 1600; //anti clockwise
  int right_servo_PWM_turn_left = 1600; //anti clockwise


}

/* Servo motor speeds: 
1300 = fast clockwise
1400 = slow clockwise
1500 = stop
1600 = slow anticlockwise
1700 = fast anticlockwise
*/

void loop()
{
  // Read sensors
	int irValMid = irDetect(40800, irLedPinMid, irReceiverPinMid);               // Check for object at 5cm - return 0 if there is a wall
  int irValLeft = irDetect(41500, irLedPinLeft, irReceiverPinLeft);            // Check for object at 5cm - return 0 if there is a wall
  int irValRight = irDetect(41500, irLedPinRight, irReceiverPinRight);         // Check for object at 5cm - return 0 if there is a wall
  
  // Compute state
  uint8_t state = (irValLeft << 2) | (irValMid << 1) | irValRight;            // Example: 3b'001 = No wall on the right.
  
  // Call action
  actions[state]();

  delay(200);
}


// ------------------------------------------------------------

// left wheel moves anticlockwise & right wheel moves clockwise
void forward() 
{
  servoLeft.writeMicroseconds(left_servo_PWM); //  anti clockwise 
  servoRight.writeMicroseconds(right_servo_PWM); // clockwise
}


// turn right = left wheel moves anticlockwise (forward) & right wheel moves anticlockwise (reverse)
// turn left = left wheel moves clockwise (reverse) & right wheel moves clockwise (forward)
void stop() {
    servoLeft.writeMicroseconds(1500);
  	servoRight.writeMicroseconds(1500);
}

void left() {
  	servoLeft.writeMicroseconds(right_servo_PWM); // clockwise
  	servoRight.writeMicroseconds(right_servo_PWM); //clockwise
  	delay(3000); //tweak to get correct angle e.g. 90 degree turn.
    stop();
}
  
void right() {
  	servoLeft.writeMicroseconds(left_servo_PWM); // anti
  	servoRight.writeMicroseconds(left_servo_PWM); //anti
  	delay(3000); //tweak to get correct angle e.g. 90 degree turn.
  	stop();
}


void full_turn() {
    // ADD HERE: full turn logic
    delay(3000);
    stop();
}
  

  
// IR Object Detection Function
int irDetect(long frequency, int irLedPin, int irReceiverPin)
{
  tone(irLedPin, frequency);                 // Turn on the IR LED square wave
  delay(1);                                  // Wait 1 ms
  int ir = digitalRead(irReceiverPin);       // IR receiver -> ir variable
  noTone(irLedPin);                          // Turn off the IR LED
  delay(1);                                  // Down time before recheck
  return ir;                                 // Return 0 detect, 1 no detect
}
  
  
  
  
  
