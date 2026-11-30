/*
  AECTS - Automatic Electronic Component Testing System

  Serial Monitor commands:
  R = Resistance measurement
  C = Capacitance measurement
  D = Diode testing

  D10 = Drive pin
  A0  = Voltage sensing pin

  Test terminals:
  A = Measurement junction
  B = GND
*/
const int drivePin = 10;
const int sensorPin = A0;
const float Rref = 10000.0;
const float VCC = 5.0;
 
void setup() 
{
  Serial.begin(9600);

  pinMode(drivePin, OUTPUT);
  digitalWrite(drivePin, LOW); 
  showMenu();
} 

void loop() 
{
  if (Serial.available() > 0) 
  {
    char choice = Serial.read();

    if (choice == 'R' || choice == 'r') 
    {
      measureResistance();
    }
    else if (choice == 'C' || choice == 'c') 
    {
      measureCapacitance();
    }
    else if (choice == 'D' || choice == 'd') 
    {
      testDiode();
    }
    else if (choice != '\n' && choice != '\r') 
    {
      Serial.println("Invalid selection.");
    }
    showMenu();
  }
} 

void showMenu() 
{
  Serial.println();
  Serial.println("Select component:");
  Serial.println("R - Resistance");
  Serial.println("C - Capacitance");
  Serial.println("D - Diode"); 
} 

int readAverage() 
{
  long total = 0;

  for (int i = 0; i < 10; i++) 
  {
    total += analogRead(sensorPin);
    delay(2);
  }
  return total / 10;
} 

void measureResistance() 
{
  Serial.println();
  Serial.println("RESISTANCE MODE");

  digitalWrite(drivePin, HIGH);

  delay(100);

  int adcValue = readAverage();

  float voltage = adcValue * VCC / 1023.0;

  digitalWrite(drivePin, LOW);

  Serial.print("ADC Value: ");
  Serial.println(adcValue);

  if (adcValue <= 2) 
  {
    Serial.println("Short circuit or very low resistance.");
  }
  else if (adcValue >= 1021) 
  {
    Serial.println("Open circuit or very high resistance.");
  }
  else 
  {
    float Rx = Rref * voltage / (VCC - voltage);

    Serial.print("Measured Resistance: ");
    Serial.print(Rx, 2);
    Serial.println(" Ohms");
  }
}
 
void measureCapacitance() 
{
  Serial.println();
  Serial.println("CAPACITANCE MODE");
 
  digitalWrite(drivePin, LOW);

  unsigned long dischargeStart = millis();

  while (analogRead(sensorPin) > 10 && millis() - dischargeStart < 60000UL) 
  {
    delay(5);
  }

  if (analogRead(sensorPin) > 10) 
  {
    Serial.println("Discharge timeout.");
    Serial.println("Check capacitor connections.");
    return;
  } 
  
  digitalWrite(drivePin, HIGH);
  unsigned long startTime = micros();
  int adcValue = 0;

  while (adcValue < 647 && (unsigned long)(micros() - startTime) < 30000000UL) 
  {
    adcValue = analogRead(sensorPin);
  }

  unsigned long endTime = micros();
 
  digitalWrite(drivePin, LOW);

  if (adcValue < 647) 
  {
    Serial.println("Charging timeout.");
    Serial.println("Capacitance too high or circuit problem.");
    return;
  } 
  
  float timeSeconds = (endTime - startTime) / 1000000.0;
  float capacitance = timeSeconds / Rref;

  Serial.print("Charging Time: ");
  Serial.print(timeSeconds, 4);
  Serial.println(" seconds");

  Serial.print("Measured Capacitance: ");
  Serial.print(capacitance * 1000000.0, 2);
  Serial.println(" uF");
} 

void testDiode() 
{
  Serial.println();
  Serial.println("DIODE TEST MODE");

  digitalWrite(drivePin, HIGH);
  delay(100);
  int adcValue = readAverage();
  float voltage = adcValue * VCC / 1023.0;

  digitalWrite(drivePin, LOW);

  Serial.print("Measured Voltage: ");
  Serial.print(voltage, 3);
  Serial.println(" V");

  if (voltage > 4.5) 
  {
    Serial.println("No forward conduction.");
    Serial.println("Check diode orientation or connection.");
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
