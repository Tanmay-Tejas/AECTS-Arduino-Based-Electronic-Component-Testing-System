const int drivePin = 9;    
const int sensorPin = A2;  
const float VCC = 5.0;

void setup() 
{
  Serial.begin(9600);
  pinMode(drivePin, OUTPUT);
  digitalWrite(drivePin, LOW); 
  Serial.println("DIode Testing System");
  Serial.println("Connect diode and send D");
}

void loop() 
{
  if (Serial.available() > 0) 
  {
    char command = Serial.read();

    if (command == 'D' || command == 'd') 
    {
      Serial.println();
      Serial.println("Diode Testing Mode"); 
      
      digitalWrite(drivePin, HIGH);
      delay(100);
 
      int adcValue = analogRead(sensorPin);
      float voltage = adcValue * VCC / 1023.0;
 
      digitalWrite(drivePin, LOW);

      Serial.print("ADC Value: ");
      Serial.println(adcValue);

      Serial.print("Measured Voltage: ");
      Serial.print(voltage, 3);
      Serial.println(" V");

      if (voltage > 4.5) 
      {
        Serial.println("No forward conduction detected.");
        Serial.println("Diode may be reversed or disconnected.");
      }
      else if (voltage < 0.1) 
      {
        Serial.println("Possible short circuit.");
      }
      else 
      {
        Serial.println("Forward conduction detected.");
        Serial.print("Diode Forward Voltage: ");
        Serial.print(voltage, 3);
        Serial.println(" V");
      }
    }
  }
}
