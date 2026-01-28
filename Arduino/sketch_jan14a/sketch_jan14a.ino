#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClientSecureBearSSL.h>

const char* ssid = "A34";
const char* password = "Dominique1@";

const char* url = "https://darkviolet-ape-933038.hostingersite.com/"; // endpoint

void blink(int times, int onMs, int offMs) {
  for (int i = 0; i < times; i++) {
    digitalWrite(LED_BUILTIN, LOW);   // liga (ativo LOW)
    delay(onMs);
    digitalWrite(LED_BUILTIN, HIGH);  // desliga
    delay(offMs);
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, HIGH);

  WiFi.begin(ssid, password);
  Serial.print("Conectando ao WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    blink(1, 100, 400);
  }

  Serial.println("\nWiFi conectado!");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;

    // Cliente HTTPS (TLS)
    std::unique_ptr<BearSSL::WiFiClientSecure> client(new BearSSL::WiFiClientSecure);
    client->setInsecure(); // ignora validação do certificado (mais fácil pra Hostinger)

    http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);

    Serial.println("\nGET: " + String(url));

    if (!http.begin(*client, url)) {
      Serial.println("Falha no http.begin()");
      blink(10, 50, 50);
      delay(2000);
      return;
    }

    int httpCode = http.GET();

    if (httpCode > 0) {
      Serial.println("HTTP Code: " + String(httpCode));

      if (httpCode == HTTP_CODE_OK) {
        String payload = http.getString();
        payload.trim();

        Serial.print("Resposta bruta: '");
        Serial.print(payload);
        Serial.println("'");

        if (payload == "1") {
          digitalWrite(LED_BUILTIN, LOW);   // liga
        } else if (payload == "0") {
          digitalWrite(LED_BUILTIN, HIGH);  // desliga
        } else {
          Serial.println("Resposta inválida (esperado 0 ou 1).");
          blink(15, 50, 50);
        }
      } else {
        Serial.println("Servidor respondeu mas não foi 200.");
        blink(5, 100, 100);
      }
    } else {
      // Aqui entra quando dá erro de conexão/SSL/DNS etc.
      Serial.println("Erro HTTP (negativo): " + String(httpCode));
      Serial.println("Detalhe: " + http.errorToString(httpCode));
      blink(15, 100, 100);
    }

    http.end();
  } else {
    Serial.println("WiFi desconectado.");
    blink(3, 200, 200);
  }

  delay(600); // 5 segundos (antes estava 500ms)
}
