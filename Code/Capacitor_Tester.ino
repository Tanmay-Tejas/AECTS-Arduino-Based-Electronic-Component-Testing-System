const int chargePin = 7;
const int sensorPin = A0;
const float R = 10000.0;
const float VCC = 5.0;

void setup() 
{
  Serial.begin(9600);
  pinMode(chargePin, OUTPUT);
  digitalWrite(chargePin, LOW);
}

void loop()
{
  digitalWrite(chargePin, LOW);
  delay(3000); 
  digitalWrite(chargePin, HIGH);

  unsigned long startTime = micros();
  int adcValue = 0;

  while (adcValue < 647) 
  {
    adcValue = analogRead(sensorPin);
  }

  unsigned long endTime = micros();
  float timeSeconds = (endTime - startTime) / 1000000.0;
  float capacitance = timeSeconds / R;

  Serial.print("Charging time: ");
  Serial.print(timeSeconds, 4);
  Serial.println(" seconds");

  Serial.print("Capacitance: ");
  Serial.print(capacitance * 1000000.0, 2);
  Serial.println(" uF");

  digitalWrite(chargePin, LOW);

  delay(2000);
}
