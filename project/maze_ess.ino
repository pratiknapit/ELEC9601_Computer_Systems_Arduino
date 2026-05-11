#include <Servo.h>
void PIN(){}
const int irL = 10,  irF = 6,  irR = 2;
const int rdL = 11,  rdF = 7,  rdR = 3;
const int ledL = A2, ledF = A1, ledR = A0;
//-------------------------------------------------
// MOTION  — fill after rpmsweep and calibration:
// PWM works like math angle on polar coordinate
// + = anticlockwise
// - = clockwise
struct Motion { int l; int r; };
// (+,-) is forward (-,+) backward
struct Motion FWD      = { 73, -100}; // straight
struct Motion NUDGE_L  = {  50, -100}; // drift left  (right wall close)
struct Motion NUDGE_R  = { 100,  -50}; // drift right (left wall close)
struct Motion TURN_R   = { 100,  0}; // spin right 90°
struct Motion TURN_L   = {0, -100}; // spin left  90°
struct Motion STOP     = {   -5,    0};
// turn durations (ms) and time for Move fwd 1 wall duration after calibration
const int TL90   = 1100;
const int TR90   = 900;
//--- servo ----
Servo sL, sR;

// ------- Sensor freq by zone ---------
long f[3]; // calibrated frequencies: [0]=left [1]=front [2]=right

// ---- SETUP ----------------
void setup() {
	pinMode(irL, OUTPUT); 	pinMode(irF, OUTPUT); 	pinMode(irR, OUTPUT);
	pinMode(rdL, INPUT);  	pinMode(rdF, INPUT);  	pinMode(rdR, INPUT);
	pinMode(ledL, OUTPUT);	pinMode(ledF, OUTPUT);	pinMode(ledR, OUTPUT);

	sL.attach(13); sR.attach(12);
	Serial.begin(9600);
	delay(5000);

	f[0] = 38000;
	f[1] = 38000;
	f[2] = 38000;
}

//----------------------- MAIN LOOP -------------
void loop() {
	int L = ledDetect(irL, rdL, ledL, f[0]);
	int M = ledDetect(irF, rdF, ledF, f[1]);
	int R = ledDetect(irR, rdR, ledR, f[2]);
	// fsweeptask(irF,rdF,ledF);
	// rpmsweeptask();
	// move(NUDGE_R); delay(500); move(FWD);
	navigateEssential(L, M, R);
	// navigateExt(L,M,R);
	// navigateAdv(L,M,R);
}

// ----- SENSOR FUNCTIONS ----------

int detect(int ir, int rd, long f) {
	tone(ir, f); delay(1);
	int hit = !digitalRead(rd); 
	noTone(ir);     delay(1);
	return hit; // 1 means hit
}

// sense + light LED + serial print
int ledDetect(int ir, int rd, int led, long f) {
	int hit = detect(ir, rd, f);
	digitalWrite(led, hit ? HIGH : LOW);
	Serial.println(hit);
	return hit;
}

// return distance zone
int zone(int ir, int rd) {
	int count = 0;
	for (long f = 42000; f >= 38000; f -= 1000) {
		count += detect(ir, rd, f); // count detections as sensitivity increases
	}
	return count; // fallback: most sensitive
}


// ----  SERVO and MOTION ---

void move(struct Motion m) {
  sL.writeMicroseconds(1500 + m.l);
  sR.writeMicroseconds(1500 + m.r);
}
void stop()  		{ move(STOP); }
void turnR() 		{ move(TURN_R); delay(TR90);  stop(); }
void turnL() 		{ move(TURN_L); delay(TL90);  stop(); }

// -----  Navigate)
//  L, F, R  = walls (left, front, right). !L means no left wall
void navigateEssential(int L, int F, int R){
	// if LFR : stop
	// if _FR or LF_: turn to no wall
	// else forward
// if drift => need adjustment logic
	if (L && F && R)  {delay(400); stop();}
	else if (F && !R) {delay(50); turnR();}
	else if (F && !L) {delay(50); turnL();}
	else 		  {move(FWD);}
	// Adjusting to keep center
	if (L && F && R)  {delay(400); stop();}
	else if (zone(irL,rdL) > zone(irR, rdR)){move(NUDGE_R);delay(50); Serial.println("too close left");}
	else	{move(NUDGE_L); delay(50);Serial.println("too close right");}
}
