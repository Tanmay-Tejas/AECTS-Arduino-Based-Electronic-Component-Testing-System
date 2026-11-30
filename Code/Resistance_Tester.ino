const int sensorPin = A0;
const float VCC = 5.0;
const float Rref = 10000.0;   

void setup() 
{
  Serial.begin(9600);
}

void loop() 
{
  int adcValue = analogRead(sensorPin);
  float voltage = adcValue * (VCC / 1023.0);

  if (voltage >= VCC - 0.01) 
  {
    Serial.println("Resistance too high or open circuit");
  }
  else if (voltage <= 0.01) 
  {
    Serial.println("Resistance too low or short circuit");
  }
  else 
  {
    float Rx = Rref * voltage / (VCC - voltage);

    Serial.print("ADC Value: ");
    Serial.println(adcValue);

    Serial.print("Measured Voltage: ");
    Serial.print(voltage, 3);
    Serial.println(" V");

    Serial.print("Measured Resistance: ");
    Serial.print(Rx, 2);
    Serial.println(" Ohms");
  } 
  
  delay(1000);
}
