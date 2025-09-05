#include <ArduinoWiFiServer.h>
#include <ESP8266WiFi.h>
#include <ESP8266WiFiAP.h>
#include <ESP8266WiFiGeneric.h>
#include <ESP8266WiFiGratuitous.h>
#include <ESP8266WiFiMulti.h>
#include <ESP8266WiFiSTA.h>
#include <ESP8266WiFiScan.h>
#include <ESP8266WiFiType.h>
#include <WiFiClient.h>
#include <WiFiClientSecure.h>
#include <WiFiClientSecureBearSSL.h>
#include <WiFiServer.h>
#include <WiFiServerSecure.h>
#include <WiFiServerSecureBearSSL.h>
#include <WiFiUdp.h>

#include <Adafruit_MQTT.h>
#include <Adafruit_MQTT_Client.h>


//Wi-Fi credentials
// #define WLAN_SSID       ""
// #define WLAN_PASS       ""

#define WLAN_SSID       ""
#define WLAN_PASS       ""

//Adafruit IO credentials
#define AIO_SERVER      "io.adafruit.com"
#define AIO_SERVERPORT  1883
#define AIO_USERNAME    "olowodev"
#define AIO_KEY         ""

//WiFi and MQTT clients
WiFiClient client;
Adafruit_MQTT_Client mqtt(&client, AIO_SERVER, AIO_SERVERPORT, AIO_USERNAME, AIO_KEY);

//Create MQTT feed (change topic as needed)
Adafruit_MQTT_Publish deployPubFeed = Adafruit_MQTT_Publish(&mqtt, AIO_USERNAME "/feeds/deployDrone");

//Feed to subscribe to
Adafruit_MQTT_Subscribe deployFeed = Adafruit_MQTT_Subscribe(&mqtt, AIO_USERNAME "/feeds/deployDrone");

void connectToWiFi() {
  Serial.print("Connecting to WiFi...");
  WiFi.begin(WLAN_SSID, WLAN_PASS);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(" connected!");
}

void MQTT_connect() {
  int8_t ret;
  if (mqtt.connected()) return;

  Serial.print("Connecting to MQTT...");
  while ((ret = mqtt.connect()) != 0) {
    Serial.println(mqtt.connectErrorString(ret));
    mqtt.disconnect();
    delay(5000);
  }
  Serial.println(" connected to MQTT!");
}

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  delay(100);
  pinMode(LED_BUILTIN, OUTPUT);
  connectToWiFi();

  mqtt.subscribe(&deployFeed);
  MQTT_connect();
  Serial.print("Publishing...");
  if (!deployPubFeed.publish("Deploy Drone!")) {
    Serial.println("Failed");
  } else {
    Serial.println("OK");
  }

}

void loop() {
  // put your main code here, to run repeatedly:
  MQTT_connect();
  Adafruit_MQTT_Subscribe *subscription;
  while ((subscription = mqtt.readSubscription(1000))) {
    if (subscription == &deployFeed) {
      Serial.println("Drone Deployed!");
      for (int i = 0; i < 5; i++) {
        digitalWrite(LED_BUILTIN, LOW);
        delay(500);
        digitalWrite(LED_BUILTIN, HIGH);
        delay(500);
      }
    }
  }

}
 