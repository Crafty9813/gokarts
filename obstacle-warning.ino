// Inspired by the BMW parking assist sound (my mom drives a BMW) to alert when cars or objects are too close to the car.

#define TRIG_PIN 9
#define ECHO_PIN 10
#define BUZZER_PIN 6

long duration;
int distance;

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  Serial.begin(9600);
}

void loop() {
  // Ultrasonic pulse
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  // Read echo
  duration = pulseIn(ECHO_PIN, HIGH, 30000);

  // distance (cm)
  distance = duration * 0.034 / 2;

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // BMW-style parking assist sounds
  if (distance > 100 || distance == 0) {
    noTone(BUZZER_PIN);
  }

  else if (distance > 70) {
    // Far away: slow beeps
    tone(BUZZER_PIN, 1000);
    delay(100);
    noTone(BUZZER_PIN);
    delay(900);
  }

  else if (distance > 40) {
    // Closer: medium beeps
    tone(BUZZER_PIN, 1300);
    delay(120);
    noTone(BUZZER_PIN);
    delay(400);
  }

  else if (distance > 20) {
    // Close: fast beeps
    tone(BUZZER_PIN, 1600);
    delay(100);
    noTone(BUZZER_PIN);
    delay(150);
  }

  else {
    // Extremely close: continuous warning
    tone(BUZZER_PIN, 2000);
  }
}
