#define BLYNK_TEMPLATE_ID "TMPL6LHdKIu2P"
#define BLYNK_TEMPLATE_NAME "Lights Control"
#define BLYNK_AUTH_TOKEN "gkB2JEooPJXy3CJdgqy83_GuDBBpxR1e"

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

// Wi-Fi credentials
char ssid[] = "Hafizs iPhone";
char pass[] = "hafizshalg";

// LED pin
#define LED_R 2
#define LED_G 4
#define LED_Y 5

// This function is called whenever the Blynk button connected to Virtual Pin V0 changes its value.
BLYNK_WRITE(V0)
{
  int ledState = param.asInt();

  digitalWrite(LED_R, ledState);

  if (ledState == 1)
  {
    Serial.println("Red LED: ON");
  }
  else
  {
    Serial.println("Red LED: OFF");
  }
}

// This function is called whenever the Blynk button connected to Virtual Pin V1 changes its value.
BLYNK_WRITE(V1)
{
  int ledState = param.asInt();

  digitalWrite(LED_G, ledState);

  if (ledState == 1)
  {
    Serial.println("Green LED: ON");
  }
  else
  {
    Serial.println("Green LED: OFF");
  }
}

// This function is called whenever the Blynk button connected to Virtual Pin V2 changes its value.
BLYNK_WRITE(V2)
{
  int ledState = param.asInt();

  digitalWrite(LED_Y, ledState);

  if (ledState == 1)
  {
    Serial.println("Yellow LED: ON");
  }
  else
  {
    Serial.println("Yellow LED: OFF");
  }
}

void setup()
{
  Serial.begin(115200);
  pinMode(LED_R, OUTPUT);
  pinMode(LED_G, OUTPUT);
  pinMode(LED_Y, OUTPUT);

  // Initially turn LED OFF
  digitalWrite(LED_R, LOW);
  digitalWrite(LED_G, LOW);
  digitalWrite(LED_Y, LOW);

  // Connect ESP32 to Blynk
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  Serial.println("Connecting to Blynk...");
}

void loop()
{
  Blynk.run();
}