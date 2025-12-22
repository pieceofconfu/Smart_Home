#define MQ4_ANALOG A0
#define MQ4_DIGITAL D1

void setup() {
  Serial.begin(9600);
  pinMode(MQ4_DIGITAL, INPUT);
  Serial.println("MQ4 Test Basliyor...");
}

void loop() {
  int analog_deger = analogRead(MQ4_ANALOG);
  int dijital_deger = digitalRead(MQ4_DIGITAL);

  Serial.print("Analog: ");
  Serial.print(analog_deger);
  Serial.print(" | Dijital: ");
  Serial.println(dijital_deger);

  delay(500);
}