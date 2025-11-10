#include <OneWire.h>
#include <DallasTemperature.h>

const int SENSOR_PIN = 13;
const int COOLER_RELAY_PIN = 18;
const int HEATER_RELAY_PIN = 19;

OneWire oneWire(SENSOR_PIN);
DallasTemperature tempSensor(&oneWire);

float tempCelsius;
float tempFahrenheit;

void setup()
{
  Serial.begin(9600);
  tempSensor.begin();

  pinMode(COOLER_RELAY_PIN, OUTPUT);
  pinMode(HEATER_RELAY_PIN, OUTPUT);
  
  digitalWrite(COOLER_RELAY_PIN, HIGH);
  digitalWrite(HEATER_RELAY_PIN, HIGH);

}

void loop()
{
  tempSensor.requestTemperatures();
  tempCelsius = tempSensor.getTempCByIndex(0);
  Serial.println("Current temperature: ");
  Serial.println(tempCelsius);
  
  if (tempCelsius >= 28){
    digitalWrite(COOLER_RELAY_PIN, LOW);
    digitalWrite(HEATER_RELAY_PIN, HIGH);  
    Serial.println("Cooling...");  
  }
  else if (tempCelsius <= 27) {
    digitalWrite(HEATER_RELAY_PIN, LOW);  
    digitalWrite(COOLER_RELAY_PIN, HIGH);
    Serial.println("Heating...");
  } else {
      digitalWrite(COOLER_RELAY_PIN, HIGH);
      digitalWrite(HEATER_RELAY_PIN, HIGH);
      Serial.println("Normal temperature...");
      Serial.println("Cooler & Heater are off...");  
  }
  delay(2000);
}
