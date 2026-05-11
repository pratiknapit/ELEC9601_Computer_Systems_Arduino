const int irLedPinMid=6, irReceiverPinMid=7;   // Select these to match the IR LED/receiver pair that you are using
const int redLedPinMid = A1;                    // Select this to match the red LED next to the IR receiver you are using

const int irLedPinLeft=10, irReceiverPinLeft=11;   // Select these to match the IR LED/receiver pair that you are using
const int redLedPinLeft = A2;  

const int irLedPinRight=2, irReceiverPinRight=3;   // Select these to match the IR LED/receiver pair that you are using
const int redLedPinRight = A0;  


void setup()                                 // Built-in initialization block
{
   pinMode(irReceiverPinMid, INPUT);            // IR receiver pin is an input
   pinMode(irLedPinMid, OUTPUT);                // IR LED pin is an ouput
   pinMode(redLedPinMid, OUTPUT);               // Red LED pin is an output

   pinMode(irReceiverPinLeft, INPUT);            // IR receiver pin is an input
   pinMode(irLedPinLeft, OUTPUT);                // IR LED pin is an ouput
   pinMode(redLedPinLeft, OUTPUT); 

   pinMode(irReceiverPinRight, INPUT);            // IR receiver pin is an input
   pinMode(irLedPinRight, OUTPUT);                // IR LED pin is an ouput
   pinMode(redLedPinRight, OUTPUT); 
   Serial.begin(9600);                       // Set data rate to 9600 bps
}  
 
void loop()                                  // Main loop auto-repeats
{
  
// Mid ----------------------------------------------------------------------------------------------------------------
  int irValMid = irDetect(40800, irLedPinMid, irReceiverPinMid);               // Check for object
  int irValLeft = irDetect(41500, irLedPinLeft, irReceiverPinLeft);               // Check for object
  int irValRight = irDetect(41500, irLedPinRight, irReceiverPinRight);               // Check for object
  
  Serial.println(irValMid);                     // Display 1/0 no detect/detect
  if (irValMid == 0)                            // Optional - display detection by setting red LED high
  {
    digitalWrite(redLedPinMid, HIGH);             
  }
  // delay(500);                                // 0.5 second delay - just long enough to see the LED blink


// Left ----------------------------------------------------------------------------------------------------------------

  Serial.println(irValLeft);                     // Display 1/0 no detect/detect
  if (irValLeft == 0)                            // Optional - display detection by setting red LED high
  {
    digitalWrite(redLedPinLeft, HIGH);             
  }
  // delay(500);                                // 0.5 second delay - just long enough to see the LED blink

// Right ----------------------------------------------------------------------------------------------------------------

  Serial.println(irValRight);                     // Display 1/0 no detect/detect
  if (irValRight== 0)                            // Optional - display detection by setting red LED high
  {
    digitalWrite(redLedPinRight, HIGH);             
  }
  
  delay(500);                                // 0.5 second delay - just long enough to see the LED blink

  digitalWrite(redLedPinMid, LOW);
  digitalWrite(redLedPinLeft, LOW);
  digitalWrite(redLedPinRight, LOW);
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
