#include <Servo.h>

struct Sensor { int ir, rd, led; long f; };
Sensor sensors[3] = {
  {10, 11, A2, 38000}, // Left
  {6, 7, A1, 41000},  // Front
  {2, 3, A0, 38000}   // Right
};
// ------------------------------------------------------------------ MOTION -------------
// PWM works like math angle on polar coordinate as offset from 1500
// + = anticlockwise, - = clockwise
struct Motion { int l; int r; };
// (+,-) forward | (-,+) backward | ()
// Calibrated pwm offset (left, right)
const Motion 	FWD = {73, -100},
							NUDGE_L = {50, -100},
							NUDGE_R = {100, -50},
							TURN_L = {0, -100},
							TURN_R = {100, 0},
							UTURN = {100, 100}, // Turning right
							STOP = {-5, 0};
// Turn Duration
const int 		TL90  = 1100,
							TR90  = 900,
							T180  = 1700,
							TWALL = 300;

int in = 0; // means in long corridor

Servo sL, sR;

// ----------------------------------------------------------------------------------- NAV LOGIC -------------
void corridor(int F) {
  if (!F) {
    move(FWD);
    if (zone(0) > zone(2)) { move(NUDGE_R); delay(50); }
    else { move(NUDGE_L); delay(50); }
  } else { stop(); }
}

void hugRight(int F, int R) {
  if (!R) { delay(300); turnR(); one(); } 
  else if (F) { turnL(); one(); } 
  else { move(FWD);
					if (zone(2) >= 3) { move(NUDGE_L); delay(50); move(NUDGE_R); delay(20); } // too close right
					else if (zone(0) >= 4) { move(NUDGE_R); delay(50); move(NUDGE_L); delay(20); } // too close left
				}
}

// ------------------------------------------------------------------- SENSOR FUNCTIONS ----------
int detect (int i, long f = 0) {
	if (f == 0) {f = sensors[i].f;} // when f not provided use the default, provide for zone detection
	tone(sensors[i].ir, f); delay(1);
	int hit = !digitalRead(sensors[i].rd); 
	noTone(sensors[i].ir);
	digitalWrite(sensors[i].led, hit);
	return hit; // 1 means hit
}

// count f that detect wall, higher value = closer to wall
int zone(int i) {
	int count = 0;
	for (long f = 42000; f >= 38000; f -= 1000) {
		count += detect(i,f);
	}
	return count; 
}

// ----------------------------------------------------------------  SERVO and MOTION ---
void move(struct Motion m) {
  sL.writeMicroseconds(1500 + m.l);  sR.writeMicroseconds(1500 + m.r);
}

void stop()  		{ move(STOP); }
void turnR() 		{ move(TURN_R); delay(TR90);  stop(); }
void turnL() 		{ move(TURN_L); delay(TL90);  stop(); }
void uTurn() 		{ move(UTURN);  delay(T180); 	stop(); }
void one() 			{ move(FWD);   	delay(TWALL); stop(); }


// -------------------------------------------------------------------------------- SETUP ----------------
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

// ----------------------------------------------------------------------------------- MAIN LOOP -------------
void loop() {
  int L = detect(0); int F = detect(1); int R = detect(2);

  if (L && R) {
	if (in) {}
  } else {
	in = 0; hugRight(F, R);
  }

  if (L && R) {
    if (!in) { delay(300); in = 1; } // delay make sure robot move into the corridor at the center of the first cell
		else if (!F || in) { corridor(F); } // in make sure that it don't uturn when there's F 
    else if (F) { uTurn(); in = 0; } 
  } else { in = 0; hugRight(F, R); }
}