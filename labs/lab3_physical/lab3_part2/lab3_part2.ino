/*
Tweak and test out different PWM values to ensure that forward and reverse movement is straight, right and left turn exactly 90 degrees.
*/

#include <Servo.h>

Servo servoLeft;
Servo servoRight;

void stop();
void forward();
void reverse();
void right();
void left();

void setup()
{
  Serial.begin(9600);
  servoLeft.attach(13);
  servoRight.attach(12);
  delay(1000);
  forward();
}

/*
1300 = fast clockwise
1400 = slow clockwise
1500 = stop
1600 = slow anticlockwise
1700 = fast anticlockwise
*/

void loop()
{
}

void stop() {
    servoLeft.writeMicroseconds(1500);
  	servoRight.writeMicroseconds(1500);
}

// left wheel moves anticlockwise & right wheel moves clockwise for 3 seconds
void forward() 
{
  servoLeft.writeMicroseconds(1700); 
  servoRight.writeMicroseconds(1300);
  delay(3000);
  stop();
}

// left wheel moves clockwise & right wheel moves anticlockwise for 3 seconds
void reverse()
{
  servoLeft.writeMicroseconds(1300); 
  servoRight.writeMicroseconds(1700);
  delay(3000);
  stop();
}


// turn right = left wheel moves anticlockwise (forward) & right wheel moves anticlockwise (reverse)
// turn left = left wheel moves clockwise (reverse) & right wheel moves clockwise (forward)
void left() {
  	servoLeft.writeMicroseconds(1300); // clockwise
  	servoRight.writeMicroseconds(1300); //clockwise
  	delay(3000); //tweak to get correct angle e.g. 90 degree turn.
    stop();
}
  
void right() {
  	servoLeft.writeMicroseconds(1700); // anti
  	servoRight.writeMicroseconds(1700); //anti
  	delay(3000); //tweak to get correct angle e.g. 90 degree turn.
  	stop()
}
  
  
  
  
  
  
  
  
  

