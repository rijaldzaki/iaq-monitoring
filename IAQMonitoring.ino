#define BLYNK_TEMPLATE_ID "TMPL6kFlKXbTk"
#define BLYNK_TEMPLATE_NAME "IAQ Monitoring"
#define BLYNK_AUTH_TOKEN "OA-fyfskvUSeJTIZIYJUQhuU8-lRTs56"

#define BLYNK_PRINT Serial
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <DHT.h>
#include <MQ2.h>

char auth[] = BLYNK_AUTH_TOKEN;
char ssid[] = "ZABRINA";
char pass[] = "zabrinadiza";  

#define DHTPIN 27 
#define DHTTYPE DHT22  
DHT dht(DHTPIN, DHTTYPE);

int pin = 34;
int lpg, co, smoke;
MQ2 mq2(pin);

BlynkTimer timer;

void sendSensor()
{
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (isnan(h) || isnan(t)) {
    Serial.println("Failed to read from DHT sensor!");
    return;
  }

  float* values= mq2.read(true);
  lpg = mq2.readLPG();
  co = mq2.readCO();
  smoke = mq2.readSmoke();

  Blynk.virtualWrite(V3, smoke);
  Blynk.virtualWrite(V4, lpg);
  Blynk.virtualWrite(V5, co);
  Blynk.virtualWrite(V0, t);
  Blynk.virtualWrite(V1, h);
  Serial.print("Temperature : ");
  Serial.print(t);
  Serial.print("    Humidity : ");
  Serial.println(h);

  if (t > 30 && h > 30 && smoke > 50 && lpg > 50) {
    Blynk.logEvent("allert_polution", "Kualitas Udara Buruk!");
  }
}


void setup()
{
  Serial.begin(115200);
  Blynk.begin(auth, ssid, pass);
  dht.begin();
  mq2.begin();
  timer.setInterval(1000L, sendSensor);
}

void loop()
{
  Blynk.run();
  timer.run();
}
