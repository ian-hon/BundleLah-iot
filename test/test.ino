// https://github.com/adafruit/DHT-sensor-library
// https://github.com/adafruit/Adafruit_Sensor
#include <stdlib.h>
#include "DHT.h"
#include <TinyGPS++.h>
#include <WiFi.h>
#include <HTTPClient.h>

const char* ssid = "s24 ultra";
const char* password = "nullnull";
const char* host = "https://ianhon.com/proxy_something_something";

TinyGPSPlus gps;
HardwareSerial GPS_Serial(1);

DHT dht(4, DHT22);

float lat = 0;
float lng = 0;
String geoTime = "1_1_1970__00_00_00";

const int MQ3_PIN = 34; // mq3 gas sensor
const int MOTION_SENSOR_PIN = 35; // PIR motion sensor

void setup() {
  Serial.begin(19200);
  GPS_Serial.begin(9600, SERIAL_8N1, 16, 17);

  dht.begin();

  // Setup sensor pins
  pinMode(MOTION_SENSOR_PIN, INPUT);
  // MQ3 is analog, no pinMode needed

  Serial.println(ssid);
  Serial.println(password);

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("connection successful");
}

void loop() {
  delay(1000);

  // #region dht section
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (isnan(h) || isnan(t)) {
    Serial.println("all NaN");
    return;
  }

  Serial.print("humidity: ");
  Serial.print(h);
  Serial.print("\ttemp: ");
  Serial.print(t);
  Serial.print("C\n");
  // #endregion

  // #region MQ3 and Motion Sensor section
  int gasValue = analogRead(MQ3_PIN);
  int motionDetected = digitalRead(MOTION_SENSOR_PIN);

  Serial.print("Gas Value: ");
  Serial.print(gasValue);
  Serial.print("\tMotion: ");
  Serial.println(motionDetected);
  // #endregion

  // #region GPS section
  while (GPS_Serial.available() > 0){
    char c = GPS_Serial.read();
    gps.encode(c);
    if (gps.location.isUpdated()){
      lat = gps.location.lat();
      lng = gps.location.lng();
      Serial.print("Latitude= "); 
      Serial.print(gps.location.lat(), 6);
      Serial.print(" Longitude= "); 
      Serial.print(gps.location.lng(), 6);
      Serial.print("  Satellites: ");
      Serial.println(gps.satellites.value());

      geoTime = "";
      if (gps.date.isValid())
      {
        geoTime += String(gps.date.month()) + "_" + String(gps.date.day()) + "_" + String(gps.date.year()) + "__";
      }

      if (gps.time.isValid())
      {
        if (gps.time.hour() < 10) geoTime += "0";
        geoTime += String(gps.time.hour()) + "_";

        if (gps.time.minute() < 10) geoTime += "0";
        geoTime += String(gps.time.minute()) + "_";

        // if (gps.time.second() < 10) Serial.print(F("0"));
        // Serial.print(gps.time.second());
        // Serial.print(F("."));

        if (gps.time.second() < 10) geoTime += "0";
        geoTime += String(gps.time.second());

        // if (gps.time.centisecond() < 10) Serial.print(F("0"));
        // Serial.print(gps.time.centisecond());
      }
      // Serial.println(geoTime);
    }
  }
  // #endregion

  // #region http section
  if(WiFi.status() != WL_CONNECTED) {
    Serial.println("disconnected");
    return;
  }

  HTTPClient c;
  char lng_buf[32];
  char lat_buf[32];

  sprintf(lng_buf, "%.6f", lng);
  sprintf(lat_buf, "%.6f", lat);

  String hmm = String(host) + "/submit/" + String(h) + "/" + String(t) + "/" + String(lng_buf) + "/" + String(lat_buf) + "/" + geoTime + "/" + String(gasValue) + "/" + String(motionDetected);
  Serial.println(hmm);
  c.begin(hmm);

  // response code
  int res = c.GET();
  
  if (res > 0) {
    Serial.println(res);
    Serial.println(c.getString());
  }
  else {
    Serial.print("err: ");
    Serial.println(res);
  }
  c.end();
  // #endregion
}