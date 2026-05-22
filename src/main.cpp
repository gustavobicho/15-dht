#include <Arduino.h>
#include <DHT.h>

#define PIN_DHT 5
#define TIPO_DHT DHT22

DHT dht(PIN_DHT, TIPO_DHT);

void setup() 
{
  Serial.begin(115200);
  Serial.println();
  Serial.println("===SENSOR DHT 22===");
  dht.begin(); //*INICIALIZA O SENSOR DHT
  Serial.println("Sensor Inicializado");
}

void loop()
{
 delay(2000);
 
 float umidade = dht.readHumidity();
 float tempCelsius = dht.readTemperature();
 float tempFahrenheit = dht.readTemperature(true);
 float semsacaoTerm = dht.computeHeatIndex(tempCelsius, umidade, false);

 if(isnan(umidade) || isnan(tempCelsius) )
 {
  Serial.println("Falha ao inciar o sensor");
  Serial.println("Verifique a conexão e o pino definido");
  return;
 }
 
  Serial.printf("Temperatura: %.1f °C | %.1f °F\n\r", tempCelsius, tempFahrenheit);
  Serial.printf("Umidade: %.0f%%\n\r", umidade);
  Serial.printf("Sensação térmica: %.1f °C\n\r", semsacaoTerm);
  Serial.print("-------------------------------------------");
}

