
#define RELAY_IN1 25

void setup() {
  pinMode(RELAY_IN1, OUTPUT);

  // Relay OFF (active-LOW module)
  digitalWrite(RELAY_IN1, HIGH);

  Serial.begin(115200);
}

void loop() {
  Serial.println("Relay ON");
  digitalWrite(RELAY_IN1, LOW);
  delay(2000);

  Serial.println("Relay OFF");
  digitalWrite(RELAY_IN1, HIGH);
  delay(2000);
}
