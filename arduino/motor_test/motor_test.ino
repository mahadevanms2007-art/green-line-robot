// Motor test. Pins: ENA=5 IN1=7 IN2=8 IN3=9 IN4=10 ENB=6
#define ENA 5
#define IN1 7
#define IN2 8
#define IN3 9
#define IN4 10
#define ENB 6

void setup() {
  pinMode(ENA, OUTPUT); pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  Serial.begin(115200);
}

void run(int a, int b, int en, int pwm, const char* name) {
  Serial.println(name);
  digitalWrite(a, pwm > 0);
  digitalWrite(b, pwm < 0);
  analogWrite(en, abs(pwm));
  delay(2000);
  analogWrite(en, 0);
  digitalWrite(a, LOW); digitalWrite(b, LOW);
  delay(1000);
}

void loop() {
  run(IN1, IN2, ENA,  180, "LEFT forward");
  run(IN1, IN2, ENA, -180, "LEFT backward");
  run(IN3, IN4, ENB,  180, "RIGHT forward");
  run(IN3, IN4, ENB, -180, "RIGHT backward");
  Serial.println("--- both forward ---");
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  analogWrite(ENA, 180); analogWrite(ENB, 180);
  delay(2000);
  analogWrite(ENA, 0); analogWrite(ENB, 0);
  delay(2000);
}
