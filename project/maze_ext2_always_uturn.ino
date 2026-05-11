#include <Servo.h>

struct Sensor { 
    int ir, rd, led; 
    long f; 
};

Sensor sensors[3] = {
  {10, 11, A2, 38000}, // Left
  {6, 7, A1, 41000},  // Front
  {2, 3, A0, 38000}   // Right
};

// Offset from 1500. + = anticlockwise, - = clockwise.
// (+, -) = forward, (-, +) = backward, 
struct Motion {
    int l;
    int r;
}

// --------------------- ADJUST THESE VALUES FOR CALIBRATION IN MAZE ----------------

// Movements = FWD, TURN_L, TURN_R
const Motion FWD = {73, -100};
const Motion NUDGE_L = {50, -100}, NUDGE_R = {100, -50};
const Motion TURN_L = {0, -100}, TURN_R = {100, 0};
const Motion U_TURN = {100, 100}; // Turning right.
const Motion STOP = {0, 0};

// Turn Duration
const int TL90  = 1100, TR90  = 900, T180  = 1700, TWALL = 300;

// -------------------------------------------------------------------------------------

// Flag for if we are in long corridor i.e. "moving forward for a while."
int in_corridor = 0;

// Left and Right servos.
Servo sL, sR;

// -----------------------  Function declarations ----------------------------------
void move(struct Motion m);
void stop();
void turnR();
void turnL();
void uTurn();
void one();
int detect(int s, long f = 0); // returns 1 if detected, 0 if not detected wall. 
int zone(int s); // returns distance to object (lower is closer)


// ------------------------ SETUP & LOOP functions for arduino ---------------------
void setup() {
	for(int i=0; i<3; i++) {
    pinMode(sensors[i].ir, OUTPUT);
    pinMode(sensors[i].rd, INPUT);
    pinMode(sensors[i].led, OUTPUT);
  }

	sL.attach(13); sR.attach(12);
	Serial.begin(9600);
	delay(5000);
}

void loop() {
    int L = detect(0); int F = detect(1); int R = detect(2);

    

    if (L && F && R) {
        // add some readjustment functionality maybe if required
        // if (in_corridor) {
        //     stop();
        // } else {
        //     uTurn();
        //     in_corridor = 0;
        // }

        // FOR NOW - ALWAYS UTURN WHEN AT DEADEND - CHANGE LATER to above.
        uTurn(); 
        in_corridor = 0;

    } else {
        // hugRight algorithm
        if (!R) { // IF RIGHT = 0 (Path free)
            turnR();
            one(); // May be needed to move robot forward after turning   
            in_corridor = 0;
        } else if (F) { // IF R=1 && F=1 (Path to left free)
            turnL();
            one();
            in_corridor = 0;
        } else { // F == 0 (Path foward is free so take it)
            move(FWD);
            // Nudge functionality only when moving forward in a corridor-like area
            if (in_corridor) {
                    if (zone(0) < zone(2)) {
                    // we are closer to the left wall 
                    move(NUDGE_R);
                    delay(25);
                } else if (zone(0) > zone(2)) {
                    move(NUDGE_L);
                    delay(25);
                } 
            } else {
                in_corridor = 1;
            }
        }
    }
}


// ------------------------------- Function descriptions ----------------------------
void move(struct Motion m) {
  sL.writeMicroseconds(1500 + m.l);  sR.writeMicroseconds(1500 + m.r);
}

void stop() {
    move(STOP); 
}

void turnR() {
    move(TURN_R);
    delay(TR90);
    stop();
}

void turnL() {
    move(TURN_L);
    delay(TL90);
    stop();
}

void uTurn() {
    move(U_TURN);
    delay(T180);
    stop();
}

void one() {
    move(FWD);
    delay(TWALL);
    stop();
}

// Takes arguments sensor & frequency
int detect (int s, long f = 0) {
	if (f == 0) {f = sensors[s].f;} // when f not provided use the default, provide for zone detection
	tone(sensors[s].ir, f); delay(1);
	int hit = !digitalRead(sensors[s].rd); 
	noTone(sensors[s].ir);
	digitalWrite(sensors[s].led, hit);
	return hit; // 1 means hit/detected
}

// count f that detect wall, lower value = closer to wall
int zone(int s) {
	int count = 0;
	for (long f = 42000; f >= 38000; f -= 500) {
		count += detect(s,f);
	}
	return count; 
}

