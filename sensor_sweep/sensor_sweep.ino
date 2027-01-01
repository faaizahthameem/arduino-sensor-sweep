#include <LiquidCrystal.h>
#include <Servo.h>

LiquidCrystal lcd(7, 8, 9, 10, 11, 12);
Servo motor;

const int servoPin = 3;
const int trigPin = 5;
const int echoPin = 6;

// ---- change these to tune it ----
const int LEFT = 15;        // where the sweep starts, in degrees
const int RIGHT = 165;      // where it turns around
const int STEP = 3;         // degrees per move
const int WAIT = 40;        // ms between moves, bigger is slower

int angle = LEFT;
int direction = STEP;

// distance in cm, or -1 if nothing is there
int readCm() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long duration = pulseIn(echoPin, HIGH, 12000);   // about 2 metres
  if (duration == 0) return -1;
  return duration * 0.0343 / 2;
}

void show(int cm) {
  lcd.setCursor(0, 0);
  lcd.print("Angle: ");
  lcd.print(angle);
  lcd.print("   ");          // wipes leftover digits
  lcd.setCursor(0, 1);
  if (cm < 0) {
    lcd.print("Nothing there");
  } else {
    lcd.print(cm);
    lcd.print(" cm          ");
  }
}

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  lcd.begin(16, 2);
  Serial.begin(9600);
  motor.attach(servoPin);
  motor.write(angle);
  delay(500);               // let the motor get to the start
}

void loop() {
  motor.write(angle);
  delay(WAIT);

  int cm = readCm();
  show(cm);

  // sends "angle,distance" to the laptop
  Serial.print(angle);
  Serial.print(",");
  Serial.println(cm);

  angle += direction;
  if (angle >= RIGHT || angle <= LEFT) {
    angle = constrain(angle, LEFT, RIGHT);
    direction = -direction;
  }
}
