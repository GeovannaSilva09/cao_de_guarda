#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>

// Credenciais da rede industrial
const char* ssid = "Samsung Galaxy";
const char* password = "12345678";
const char* serverName = "https://jsonplaceholder.typicode.com/todos/1";

int LED_VERMELHO = 19;
int LED_VERDE = 18;

void setup() {
  Serial.begin(115200);

  
  pinMode(LED_VERMELHO, OUTPUT);
  pinMode(LED_VERDE, OUTPUT);

  WiFi.begin(ssid, password);

  while(WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  } 

  Serial.println("\nConectado com Sucesso");
}


void loop() {
  if (WiFi.status() == WL_CONNECTED) {

    WiFiClientSecure *client = new WiFiClientSecure;

    if(client) {
      client->setInsecure();

      HTTPClient https;

       if(https.begin(*client, serverName)) {
          int httpCode = https.GET();

          if(httpCode == 200) {
          digitalWrite(LED_VERDE, HIGH);
          digitalWrite(LED_VERMELHO, LOW);
        } else {
          digitalWrite(LED_VERMELHO, HIGH);
          digitalWrite(LED_VERDE, LOW);
        }
        https.end();
        delete client;
       }
    }
  } else {
    digitalWrite(LED_VERMELHO, HIGH);
    digitalWrite(LED_VERDE, LOW);
  }

  delay(7000);
}