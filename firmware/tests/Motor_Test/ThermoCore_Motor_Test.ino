#define EN 18
#define IN1 17

void setup() {
  pinMode(EN, OUTPUT);
  pinMode(IN1, OUTPUT);

  digitalWrite(EN, LOW);
  digitalWrite(IN1, LOW);

  Serial.begin(115200);
  Serial.println("Type T to test motor.");
}

void loop() {
  if (Serial.available()) {
    char command = Serial.read();

    if (command == 'T' || command == 't') {
      Serial.println("Motor ON");

      digitalWrite(IN1, HIGH);
      digitalWrite(EN, HIGH);
      delay(1000);

      digitalWrite(EN, LOW);
      digitalWrite(IN1, LOW);
      Serial.println("Motor OFF");
    }
  }
}
